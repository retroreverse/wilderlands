"""Generate whole-DLL build sources from verified function-level shards.

The shards (src/partNN.c) each compile on their own and reproduce their functions of the
original DLL, but they are not link inputs: functions are not in address order, shards repeat
each other's functions for context, every shard has its own names and types for the same
address, and no data is defined.

This generator writes, for every original object (one code range + its data segment):

  * one C translation unit with that object's functions, once each, in address order, taken
    token for token from the shards.  A name a shard declares for a module address becomes a
    cast of the address's one canonical symbol to the shard's own declared type
    (`(*(name__pNN *)&d13_04f9)`), so differently typed views can share a translation unit and
    the compiler still sees the shard's types.
  * one C translation unit that defines the data segment: the original bytes as initialised
    arrays, cut at every address the code names and at every pointer, pointers written as
    initialisers that name their target.

Only C is generated.  Nothing is assembled, emitted or patched.
"""
import json, re, struct, sys, collections
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from csplit import split, tokens
import cdecl
from cdecl import Decl, sig
import typed_data


# ----------------------------------------------------------------------------- NE reader
class NE:
    WIDTH = {0: 1, 2: 2, 3: 4, 5: 2, 11: 6, 13: 4}

    def __init__(self, path):
        b = self.b = Path(path).read_bytes()
        u = lambda p: struct.unpack_from('<H', b, p)[0]
        h = self.h = struct.unpack_from('<I', b, 60)[0]
        assert b[h:h + 2] == b'NE'
        w = lambda p: u(h + p)
        pas = lambda p: b[p + 1:p + 1 + b[p]].decode('latin1')
        self.shift = w(0x32)
        self.mods = [pas(h + w(0x2a) + u(h + w(0x28) + i * 2)) for i in range(w(0x1e))]
        self.entries = {}; p = h + w(4); ordinal = 1
        while b[p]:
            count, seg = b[p], b[p + 1]; p += 2
            if not seg: ordinal += count; continue
            for _ in range(count):
                if seg == 255: es = b[p + 3]; off = u(p + 4); p += 6
                else: es = seg; off = u(p + 1); p += 3
                self.entries[ordinal] = (es, off); ordinal += 1
        self.names = []
        for start in (h + w(0x26), struct.unpack_from('<I', b, h + 0x2c)[0]):
            p = start
            while b[p]:
                s = pas(p); p += 1 + b[p]; self.names.append((s, u(p))); p += 2
        self.segs = []; self.rels = []
        for i in range(w(0x1c)):
            sector, length, flags, alloc = struct.unpack_from('<4H', b, h + w(0x22) + 8 * i)
            start = sector << self.shift; size = (length or 65536) if sector else 0
            self.segs.append(dict(n=i + 1, start=start, size=size, flags=flags, alloc=alloc,
                                  code=not flags & 1, data=b[start:start + size]))
            nrel = 0
            if flags & 0x100 and sector:
                p = start + size; nrel = u(p); p += 2
                # the sites the records name themselves: a chain that runs into one of them has
                # ended (a link word that is not FFFF where the image was changed after the link)
                heads = {struct.unpack_from('<H', b, p + 8 * k + 2)[0] for k in range(nrel)}
                for _ in range(nrel):
                    typ, fl, src, a, t = struct.unpack_from('<BBHHH', b, p); p += 8
                    kind = fl & 3
                    if kind == 0:
                        target = ('int',) + (self.entries[t] if a & 255 == 255 else (a & 255, t))
                    elif kind == 1: target = ('imp', self.mods[a - 1], t)
                    elif kind == 2: target = ('impname', self.mods[a - 1], pas(h + w(0x2a) + t))
                    else: target = ('os', a, t)
                    at = src; seen = set()
                    while True:
                        assert at not in seen
                        seen.add(at)
                        self.rels.append(dict(seg=i + 1, off=at, type=typ & 15, add=bool(fl & 4), target=target))
                        if fl & 4: break
                        nxt = u(start + at)
                        if nxt == 0xffff or nxt in heads: break
                        at = nxt
            self.segs[-1]['nrel'] = nrel


# ----------------------------------------------------------------------------- shards
def strip_comments(t):
    return re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)


def eval_conditionals(src, defines):
    """Resolve #if/#ifdef/#ifndef/#else/#endif whose condition only uses names in `defines`
    (or `defined`-ness of them); other conditionals are an error."""
    out = []; stack = []
    for line in src.split('\n'):
        s = line.strip()
        m = re.match(r'#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)', s)
        if not m:
            if all(e[0] for e in stack):
                dm = re.match(r'#\s*define\s+(\w+)\s+(-?\d+)\s*$', s)
                if dm and dm.group(1) in getattr(defines, 'settable', ()): defines[dm.group(1)] = int(dm.group(2)); out.append('')
                else: out.append(line)
            else: out.append('')
            continue
        d, rest = m.group(1), strip_comments(m.group(2)).strip()

        def cond(rest):
            expr = re.sub(r'defined\s*\(?\s*(\w+)\s*\)?', lambda k: str(int(k.group(1) in defines)), rest)
            expr = re.sub(r'\b[A-Za-z_]\w*\b', lambda k: str(defines.get(k.group(0), 0)), expr)
            expr = expr.replace('||', ' or ').replace('&&', ' and ').replace('!', ' not ').replace(' not =', '!=')
            return bool(eval(expr, {'__builtins__': {}}))
        # stack entries: [active now, some branch already taken, enclosing active]
        outer = all(e[0] for e in stack)
        if d == 'ifdef': v = rest in defines; stack.append([v, v, outer])
        elif d == 'ifndef': v = rest not in defines; stack.append([v, v, outer])
        elif d == 'if': v = cond(rest); stack.append([v, v, outer])
        elif d == 'elif':
            e = stack[-1]; v = (not e[1]) and cond(rest); e[0] = v; e[1] = e[1] or v
        elif d == 'else':
            e = stack[-1]; e[0] = not e[1]; e[1] = True
        elif d == 'endif': stack.pop()
        else: raise ValueError(line)
        out.append('')
    assert not stack
    return '\n'.join(out)


def expand_modifiers(src):
    """Object-like macros that stand for declaration modifiers only (`#define CT_FAR far`) are
    expanded here: the declarations are parsed without a preprocessor."""
    macros = {}; out = []
    for line in src.split('\n'):
        m = re.match(r'\s*#\s*define\s+(\w+)\s+([\w \t]+?)\s*$', line)
        if m and all(w in cdecl.MODS for w in m.group(2).split()):
            macros[m.group(1)] = m.group(2); out.append(''); continue
        m = re.match(r'\s*#\s*undef\s+(\w+)\s*$', line)
        if m and m.group(1) in macros: del macros[m.group(1)]; out.append(''); continue
        if macros: line = re.sub(r'\b(%s)\b' % '|'.join(map(re.escape, macros)), lambda k: macros[k.group(1)], line)
        out.append(line)
    return '\n'.join(out)


class Shard:
    def __init__(self, proj, sid, defines=None):
        self.proj = proj; self.id = self.sid = sid; self.tag = sid.replace('part', 'p')
        src = (proj.src / f'{sid}.c').read_text(encoding='latin1').replace('\r\n', '\n')
        self.map = json.loads((proj.src / f'{sid}_map.json').read_text())
        self.includes = []; self.sdk_renames = []

        def inline(text, depth=0):
            def rep(m):
                name = m.group(2)
                if m.group(1) == '<' or name.lower() in proj.sdk_headers:
                    inc = f'#include {m.group(1)}{name}{">" if m.group(1) == "<" else chr(34)}'
                    if inc not in self.includes: self.includes.append(inc)
                    return ''
                for d in proj.include_dirs(sid):
                    if (d / name).exists():
                        t = (d / name).read_text(encoding='latin1').replace('\r\n', '\n')
                        if name in self._seen: return ''
                        self._seen.add(name)
                        return inline(t, depth + 1)
                raise FileNotFoundError(name)
            return re.sub(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^>"]+)[>"][^\n]*$', rep, text, flags=re.M)
        self._seen = set()
        src = inline(src)
        # include guards and SDK renames are handled per translation unit
        keep = []
        for line in src.split('\n'):
            s = line.strip()
            m = re.match(r'#\s*define\s+(\w+)\s+sdk_(\w+)\s*$', s)
            if m and m.group(1) == m.group(2):
                if m.group(1) not in self.sdk_renames: self.sdk_renames.append(m.group(1))
                keep.append(''); continue
            keep.append(line)
        src = '\n'.join(keep)
        src = re.sub(r'^[ \t]*#[ \t]*undef[ \t]+(' + '|'.join(self.sdk_renames or ['\x00']) + r')[ \t]*$', '', src, flags=re.M)
        self.raw = src
        self.defines = defines

    def parse(self, defines):
        src = eval_conditionals(self.raw, defines)
        if getattr(self.proj, 'modifier_macros', False): src = expand_modifiers(src)
        self.items = split(src)
        return self


def sym_addr(v):
    if isinstance(v, dict) and 'segment' in v and 'offset' in v: return ('int', v['segment'], v['offset'])
    if isinstance(v, dict) and 'module' in v: return ('imp', v['module'].upper().replace('.DLL', ''), v['ordinal'])
    return None


def far_data(text, d):
    """Is the declared object itself far?  (the modifier just before its name)"""
    before = sig(text[d['a']:d['na']])
    for k, a, b, t in reversed(before):
        if t in ('far', '_far', '__far', 'huge'): return True
        if t in ('near', '_near', '__near'): return False
        if t in cdecl.QUALS: continue
        break
    return False


def shape(d, dd):
    """ptr, array, or the base type words for a plain object."""
    if dd['isfunc']: return 'func'
    after = sig(d.text[dd['nb']:dd['b']]); before = [t[3] for t in sig(d.text[dd['a']:dd['na']]) if t[3] not in cdecl.MODS and t[3] not in cdecl.QUALS]
    if after and after[0][3] == '[': return 'array'
    if after and after[0][3] == ')': return 'ptr'
    if before and before[-1] == '*': return 'ptr'
    return 'obj'


LVALUE_AFTER = re.compile(r'\s*(=[^=]|\+=|-=|\*=|/=|%=|&=|\|=|\^=|<<=|>>=|\+\+|--)')
LVALUE_BEFORE = re.compile(r'(\+\+|--|(?<![&\w)\]])\s*&)\s*$')


OPT_RE = re.compile(r'#\s*pragma\s+option\b(.*)')


class Generator:
    def __init__(self, proj):
        self.p = proj
        self.ne = NE(proj.dll)
        self.log = []

    def note(self, *a):
        self.log.append(' '.join(str(x) for x in a))

    # ---- shard analysis for one preprocessor setting
    def analyse(self, sh):
        p = self.p
        sh.typedefs = set(); sh.tags = set(); sh.enums = set(); sh.first_name = {}
        sh.aliases = {}      # name -> dict(kind='data'|'func', addr, far, typedef_text, canonical)
        sh.funcs = {}        # name -> dict(addr, head, text, owned, opts)
        sh.declstream = []   # (kind, text) to emit in the declaration section
        sh.own_protos = []
        sh.unmapped = set()
        sh.typedef_decl = {}
        opts = []            # pragma option lines seen so far
        symbols = {k[1:] if k.startswith('_') else k: sym_addr(v) for k, v in sh.map['symbols'].items()}
        symbols.update(p.extra_symbols.get(sh.sid, {}))
        for it in sh.items:
            kind, text = it[0], it[1]
            if kind == 'ws': continue
            if kind == 'pp':
                s = strip_comments(text).strip()
                m = OPT_RE.match(s)
                if m:
                    opts.append(s)
                    flags = m.group(1).split()
                    if all(f in ('-a', '-a-', '-a1', '-a2') for f in flags): sh.declstream.append(('pp', s))
                    continue
                if re.match(r'#\s*pragma\s+codeseg\b', s): continue
                if re.match(r'#\s*pragma\s+pack\b', s): opts.append(s); sh.declstream.append(('pp', s)); continue
                if re.match(r'#\s*pragma\s+warn\b', s): sh.declstream.append(('pp', s)); continue
                if re.match(r'#\s*undef\b', s): sh.declstream.append(('pp', s)); continue      # in place
                if re.match(r'#\s*(define|undef)\b', s): sh.declstream.append(('macro', text)); continue
                raise ValueError(f'{sh.id}: unhandled preprocessor line {s!r}')
            if kind == 'func':
                name, head = it[2], it[3]
                addr = symbols.get(name)
                if addr is None or addr[0] != 'int':
                    # a stub the shard compiles for context only; nothing may use it
                    sh.unmapped.add(name); self.note(f'{sh.id}: function {name} has no module address; dropped'); continue
                owned = p.owner(addr[1], addr[2]) == sh.sid and p.owned_name(addr, name)
                if name in sh.funcs and sh.funcs[name]['owned']:
                    raise ValueError(f'{sh.id}: {name} defined twice')
                if owned:
                    if re.match(r'\s*static\b', head):
                        # the data segment's unit names every function, so none can be private
                        cut = re.match(r'\s*static\s*', head).end()
                        head = head[cut:]; text = text[cut:]
                        self.note(f'{sh.id}: {name} is static in the shard; defined public')
                    od = getattr(p, 'option_defines', None); odefs = od(sh.sid, name) if od else None
                    sh.funcs[name] = dict(addr=addr, head=head, text=text, owned=True,
                                          opts=self.options_seen(sh, name, odefs) if odefs else list(opts))
                    sh.declstream.append(('ownproto', name))
                else:
                    # a context copy: only its type is kept
                    d = Decl(strip_comments(head).strip() + ';')
                    assert len(d.decls) == 1 and d.decls[0]['isfunc'], head
                    self.add_alias(sh, d, d.decls[0], addr, name)
                continue
            # declarations
            clean = strip_comments(text)
            d = Decl(clean)
            for kw, tag in cdecl.all_tagdefs(clean): sh.tags.add(tag)
            for c in cdecl.enum_constants(clean): sh.enums.add(c)
            if 'typedef' in d.storage:
                for dd in d.decls:
                    sh.typedefs.add(dd['name'])
                    sh.typedef_decl[dd['name']] = (d, dd, self.aligned(opts))
                sh.declstream.append(('decl', text)); continue
            if not d.decls:
                sh.declstream.append(('decl', text)); continue
            if any(dd['isfunc'] is False and 'extern' not in d.storage for dd in d.decls):
                if '=' in clean or any(dd['isfunc'] for dd in d.decls):
                    raise ValueError(f'{sh.id}: data definition in a shard: {clean.strip()[:80]!r}')
                # an uninitialised definition: the data unit defines every byte of the segment,
                # so only the declaration is kept
                self.note(f'{sh.id}: definition kept as a declaration: {clean.strip()[:80]}')
                clean = 'extern ' + re.sub(r'^\s*static\b', '', clean).strip()
                d = Decl(clean)
            if len(d.decls) > 1 and d.tagdefs:
                raise ValueError(f'{sh.id}: cannot split {clean.strip()[:80]!r}')
            for dd in d.decls:
                name = dd['name']; addr = symbols.get(name)
                if addr is None:
                    if dd['isfunc'] and p.known_sdk(name):
                        sh.declstream.append(('decl', d.single(dd))); continue
                    # declared (usually by the shared header) but not used by this shard's verifier
                    cands = {a for a in self.global_symbols.get(name, ()) if a}
                    if len(cands) != 1:
                        sh.unmapped.add(name); self.note(f'{sh.id}: {name} is declared but has no address; declaration dropped'); continue
                    addr = next(iter(cands))
                if dd['isfunc'] and addr[0] == 'int' and p.owner(addr[1], addr[2]) == sh.sid and self.defined_here(sh, name):
                    sh.declstream.append(('decl', d.single(dd))); continue
                self.add_alias(sh, d, dd, addr, name)

    def options_seen(self, sh, name, defines):
        """The option pragmas in front of a function when the shard is compiled with `defines`."""
        src = eval_conditionals(sh.raw, dict(defines))
        if getattr(self.p, 'modifier_macros', False): src = expand_modifiers(src)
        opts = []
        for it in split(src):
            if it[0] == 'pp':
                s = strip_comments(it[1]).strip()
                if OPT_RE.match(s) or re.match(r'#\s*pragma\s+pack\b', s): opts.append(s)
            elif it[0] == 'func' and it[2] == name: return opts
        raise ValueError(f'{sh.id}: {name} is not defined with {defines}')

    def defined_here(self, sh, name):
        return any(it[0] == 'func' and it[2] == name for it in sh.items)

    def add_alias(self, sh, d, dd, addr, name):
        tname = f'{name}__{sh.tag}'
        td = d.single(dd, storage='typedef', newname=tname)
        prev = sh.aliases.get(name)
        if prev:
            if prev['addr'] != addr: raise ValueError(f'{sh.id}: {name} declared for two addresses')
            if re.sub(r'\s+', '', prev['td']) == re.sub(r'\s+', '', td): return
            self.note(f'{sh.id}: {name} redeclared; first declaration kept: {prev["td"]}  |  {td}')
            return
        if not dd['isfunc']:
            sh.first_name.setdefault(addr, name)
        sh.aliases[name] = dict(kind='func' if dd['isfunc'] else 'data', addr=addr, td=td, tname=tname, orig=d.single(dd), k=len(sh.aliases) + 1,
                                far=far_data(d.text, dd) if not dd['isfunc'] else True, name=name, sh=sh,
                                shape=shape(d, dd), mk=lambda new, d=d, dd=dd: d.single(dd, newname=new),
                                mkdef=lambda new, d=d, dd=dd: d.single(dd, storage='', newname=new), d=d, dd=dd)
        sh.declstream.append(('aliasdecl', name))

    # ---- token rewriting
    def rewrite(self, sh, text, shadows=frozenset(), aliases=True, used=None, owners=None, bases=None):
        """Rename the shard's private types and, with aliases, replace the shard's names for
        module addresses.  Without `owners` only the uses are collected."""
        out = []; pos = 0; prev = prev2 = None
        toks = [x for x in tokens(text) if x[0] not in ('ws', 'comment')]
        skip = -1
        for i, (k, a, b) in enumerate(toks):
            t = text[a:b]
            if i <= skip: continue
            if k == 'word':
                member = prev == '.' or (prev == '>' and prev2 == '-')
                new = None
                if prev in cdecl.TAGKW:
                    if t in sh.tags: new = f'{sh.tag}_{t}'
                    # an SDK tag whose name is also a variable the unit hides in the SDK headers
                    elif t in getattr(self, 'tu_renames', ()): new = f'sdk_{t}'
                elif not member and t not in shadows:
                    if t in sh.unmapped: raise ValueError(f'{sh.id}: {t} is used but has no address in the map')
                    if t in sh.typedefs or t in sh.enums: new = f'{sh.tag}_{t}'
                    elif aliases and t in sh.aliases:
                        al = sh.aliases[t]
                        again = self.retarget(sh, al, text, toks, i, bases)
                        if again:
                            # the shard reaches a variable through another symbol and an offset;
                            # the original names the variable itself (its relocation record says so)
                            base, delta, ctype, skip = again
                            canon = self.canonical(base) + self.alias_suffix(sh, al, base, 1)
                            if used is not None: used.setdefault(canon, []).append(self.anchor(base, True))
                            if owners is not None:
                                out.append(text[pos:a]); pos = toks[skip][2]
                                out.append(f'(({ctype} far *)&{canon}' + (f' + {delta})' if delta else ')'))
                            prev2, prev = prev, ')'
                            continue
                        base, delta = self.locate(al, bases)
                        suffix = self.alias_suffix(sh, al, base, delta)
                        filler = self.fillers.get(base)
                        if suffix == '' and base[0] == 'imp' and self.canonical(base) in shadows:
                            # a local variable of this function has the kernel symbol's name
                            suffix = '_g'; self.import_alias[(base[1], base[2])].add(self.canonical(base) + suffix)
                        elif base[0] == 'int' and self.canonical(base) in shadows:
                            raise ValueError(f'{sh.id}: a local variable hides {self.canonical(base)}')
                        if delta or filler:
                            canon = filler or (self.canonical(base) + suffix)
                            if used is not None: used.setdefault(canon, []).append(self.anchor(base, al['far']))
                            if owners is not None:
                                new = f'(*({al["tname"]} *)((char {"far " if al["far"] else ""}*)&{canon} + {delta}))'
                        else:
                            canon = self.canonical(al['addr']) + suffix
                            if used is not None: used.setdefault(canon, []).append(al)
                            if owners is not None:
                                new = self.use(sh, al, canon, owners, text[max(0, a - 12):a], text[b:b + 6])
                if new is not None:
                    out.append(text[pos:a]); out.append(new); pos = b
            prev2, prev = prev, t
        out.append(text[pos:])
        return ''.join(out)

    def retarget(self, sh, al, text, toks, i, bases):
        """(base, offset, element type, last token used) when `name + constant` or `name.member`
        is listed by the project and lands in another symbol the function's original names."""
        p = self.p; addr = al['addr']
        if al['kind'] != 'data' or addr[0] != 'int' or not al['far'] or not bases or not bases.get(addr[1]): return None
        nxt = [text[x[1]:x[2]] for x in toks[i + 1:i + 4]]
        if (sh.sid, al['name']) in getattr(p, 'retarget_names', ()) and len(nxt) >= 2 and nxt[0] == '+' and re.fullmatch(r'0[xX][0-9a-fA-F]+|\d+', nxt[1]) \
                and (len(nxt) < 3 or nxt[2] not in ('*', '/', '%')):
            e = addr[2] + int(nxt[1], 0); ctype = 'char'; last = i + 2
        elif len(nxt) >= 2 and nxt[0] == '.' and (sh.sid, al['name'], nxt[1]) in getattr(p, 'retarget_members', {}):
            off, ctype = p.retarget_members[(sh.sid, al['name'], nxt[1])]
            e = addr[2] + off; last = i + 2
        else: return None
        lower = [x for x in bases[addr[1]] if x <= e]
        if not lower: return None
        want = max(lower)
        if want == self.locate(al, bases)[0][2]: return None
        return ('int', addr[1], want), e - want, ctype, last

    def alias_suffix(self, sh, al, base, delta):
        """A shard that gives one address (or one structure) several names compiles them as
        unrelated symbols, so the compiler loads the segment again for each.  Every such name
        keeps a link symbol of its own: the first name at an address is the plain symbol, the
        others are zero-sized objects defined at the same place (kernel variables: further
        import names for the same ordinal)."""
        if not getattr(self.p, 'alias_symbols', False) or al['kind'] != 'data': return ''
        if not delta and sh.first_name.get(base) == al['name']: return ''
        if base[0] == 'imp':
            suffix = f'_a{al["k"]}'
            self.import_alias[(base[1], base[2])].add(self.canonical(base) + suffix)
            return suffix
        if not al['far']: return ''
        if getattr(self.p, 'alias_imports_only', False): return ''
        if base[2] % 2:
            self.odd_alias.add((base, al['name'])); return ''
        suffix = f'_a{al["k"]}'
        self.alias_syms[(base[1], base[2])].add(self.canonical(base) + suffix)
        return suffix

    def locate(self, al, bases):
        """The symbol the original names at this use: (address of its start, offset into it)."""
        addr = al['addr']
        if al['kind'] != 'data' or addr[0] != 'int': return addr, 0
        seg, off = addr[1], addr[2]
        b = self.swallow.get((seg, off))
        if b is None and bases and al['far'] and bases.get(seg) and off not in bases[seg]:
            lower = [x for x in bases[seg] if x <= off]
            if lower: b = max(lower)
        if b is None or b == off: return addr, 0
        return ('int', seg, b), off - b

    def anchor(self, addr, far):
        """A plain view of a symbol that code reaches only with an offset."""
        key = (addr, far)
        if key not in self.anchors:
            self.anchors[key] = dict(kind='data', addr=addr, far=far, shape='array', name=None, sh=None, tname=None,
                                     mk=lambda new, far=far: f'extern char {"far " if far else ""}{new}[];')
        return self.anchors[key]

    def aligned(self, opts):
        on = False
        for o in opts:
            m = OPT_RE.match(o)
            if m:
                for f in m.group(1).split():
                    if f == '-a': on = True
                    elif f == '-a-': on = False
        return on

    def typekey(self, al):
        if al['sh'] is None: return al['mk']('@')
        return re.sub(r'\s+', '', self.rewrite(al['sh'], al['mk']('@'), aliases=False))

    def use(self, sh, al, canon, owners, before, after):
        own = owners[canon]
        if own is None:                       # a function with no typed owner here: neutral declaration
            return f'(*({al["tname"]} *){canon})'
        if own is al or self.typekey(own) == self.typekey(al): return canon
        if al['kind'] == 'func': return f'(*({al["tname"]} *){canon})'
        if getattr(self.p, 'alias_symbols', False):
            # another shard's differently typed view of the address: a symbol of its own with
            # that type, as in the shard (a cast of the first symbol's address is not the same
            # thing to the optimiser)
            addr = al['addr']
            if addr[0] == 'imp' or (addr[2] % 2 == 0 and not getattr(self.p, 'alias_imports_only', False)):
                keys = self.type_alias.setdefault(canon, [])
                key = self.typekey(al)
                if key not in keys: keys.append(key)
                sym = f'{canon}_t{keys.index(key) + 1}'
                decl = f'extern {al["tname"]} {sym};'
                if decl not in self.type_alias_decls: self.type_alias_decls.append(decl)
                if addr[0] == 'imp': self.import_alias[(addr[1], addr[2])].add(sym)
                else: self.alias_syms[(addr[1], addr[2])].add(sym)
                return sym
            if not getattr(self.p, 'alias_imports_only', False): self.odd_alias.add((addr, al['name']))
        if al['shape'] == 'ptr' and own['shape'] == 'ptr':
            if not (LVALUE_AFTER.match(after) or LVALUE_BEFORE.search(before)):
                return f'(({al["tname"]}){canon})'
        return f'(*({al["tname"]} *)&{canon})'

    def canonical(self, addr):
        if addr[0] == 'imp':
            return self.p.import_name(addr[1], addr[2])
        seg, off = addr[1], addr[2]
        if self.ne.segs[seg - 1]['code']:
            return self.fn_name[(seg, off)]
        self.data_points[seg].add(off)
        return f'd{seg:02}_{off:04x}'

    # ---- main
    def run(self):
        p = self.p; ne = self.ne
        out = p.out; out.mkdir(parents=True, exist_ok=True)
        self.data_points = collections.defaultdict(set)
        self.fn_name = {}
        self.anchors = {}
        self.import_alias = collections.defaultdict(set); self.alias_syms = collections.defaultdict(set); self.odd_alias = set()
        self.fillers = {}; self.ds_syms = {}; self.far_points = {}; self.type_views = []
        # variables the code unit defines itself and that span several named offsets
        self.swallow = {}
        self.spans = {}
        # every definition of every shard, per preprocessor setting of each object
        views = {}   # (shard id, frozenset(defines)) -> analysed Shard
        base = {sid: Shard(p, sid) for sid in p.shards}
        self.global_symbols = collections.defaultdict(set)
        for sid in p.shards:
            for k, v in base[sid].map['symbols'].items():
                self.global_symbols[k[1:] if k.startswith('_') else k].add(sym_addr(v))

        def view(sid, obj):
            """The shard as each of the preprocessor settings it is compiled with for this object."""
            res = []
            sets = p.defines(sid, obj)
            if isinstance(sets, dict): sets = [sets]
            for defs in sets:
                key = (sid, tuple(sorted(defs.items())))
                if key not in views:
                    sh = Shard.__new__(Shard); sh.__dict__.update(base[sid].__dict__)
                    if defs:
                        sh.id = sid + '[' + ','.join(f'{k}={v}' for k, v in sorted(defs.items())) + ']'
                        sh.tag = base[sid].tag + 'abcdefghijklmnopqrstuvwxyz'[sum(1 for k in views if k[0] == sid)]
                    sh.parse(dict(defs)); views[key] = sh
                res.append(views[key])
            return res
        # canonical function names: the owner's definition name
        for obj in p.objects:
            if obj.get('code') is None: continue
            for sid in p.shards:
              for sh in view(sid, obj):
                symbols = {k[1:] if k.startswith('_') else k: sym_addr(v) for k, v in sh.map['symbols'].items()}
                symbols.update(p.extra_symbols.get(sid, {}))
                for it in sh.items:
                    if it[0] != 'func': continue
                    addr = symbols.get(it[2])
                    if addr and addr[0] == 'int' and p.owner(addr[1], addr[2]) == sid and p.owned_name(addr, it[2]) and p.in_object(obj, addr[1], addr[2]):
                        prev = self.fn_name.get((addr[1], addr[2]))
                        if prev and prev != it[2]: raise ValueError(f'{addr}: defined as {prev} and {it[2]}')
                        self.fn_name[(addr[1], addr[2])] = it[2]
        for name, (seg, off) in p.extra_functions.items(): self.fn_name[(seg, off)] = name
        missing = [f for f in getattr(p, 'functions', ()) if (f[0], f[1]) not in self.fn_name]
        if missing:
            raise ValueError('no definition found in the owning shard for: ' + ', '.join(f'{f[3]} {f[0]}:{f[1]:04x} {p.symbol.get((f[0], f[1]))}' for f in missing))
        analysed = set()
        tus = []
        for obj in p.objects:
            if obj.get('code') is None: continue
            shards = []; best = {}
            vs = [sh for sid in p.shards for sh in view(sid, obj)]
            for sh in vs:
                if id(sh) not in analysed: self.analyse(sh); analysed.add(id(sh))
                # a function that several settings of a shard compile: one of them has the body
                # the verifier matched, the others a stub for context; the longest is the body
                for f in sh.funcs.values():
                    if p.in_object(obj, f['addr'][1], f['addr'][2]):
                        n = len(strip_comments(f['text']))
                        if f['addr'] not in best or n > best[f['addr']][0]: best[f['addr']] = (n, sh)
            for sh in vs:
                mine = [f for f in sh.funcs.values() if best.get(f['addr'], (0, None))[1] is sh]
                if mine: shards.append((sh, mine))
            tus.append((obj, shards))
        # reloc targets and reloc sites cut the data too
        self.site_points = collections.defaultdict(set); self.name_points = collections.defaultdict(set)
        for r in ne.rels:
            if not ne.segs[r['seg'] - 1]['code']:
                self.data_points[r['seg']].add(r['off']); self.data_points[r['seg']].add(r['off'] + 4)
                self.site_points[r['seg']] |= {r['off'], r['off'] + 4}
                assert r['type'] == 3 and not r['add'], r
                t = r['target']
                if t[0] == 'int' and not ne.segs[t[1] - 1]['code']: self.data_points[t[1]].add(t[2]); self.name_points[t[1]].add(t[2])
        # every address any shard names (used or not) is a cut, so data symbols are stable
        for sid in p.shards:
            for k, v in base[sid].map['symbols'].items():
                a = sym_addr(v)
                if a and a[0] == 'int' and not ne.segs[a[1] - 1]['code'] and a[2] < ne.segs[a[1] - 1]['size']:
                    self.data_points[a[1]].add(a[2]); self.name_points[a[1]].add(a[2])
        for obj in p.objects:
            for a, b in obj.get('own_spans', ()):
                self.spans[(obj['data'], a)] = b
                self.data_points[obj['data']] |= {a, b}
        # a pointer at an odd address is a member of a structure (the compiler puts every object
        # but a character array on an even address): one packed structure from the last even cut
        self.ptr_structs = collections.defaultdict(list)
        if getattr(p, 'word_aligned_objects', False):
            for obj in p.objects:
                seg = obj.get('data')
                if seg is None: continue
                cur = None
                for r in sorted(x['off'] for x in ne.rels if x['seg'] == seg):
                    if cur and r < cur[1]: cur[1] = max(cur[1], r + 4); continue
                    if r % 2 == 0: cur = None; continue
                    start = max(x for x in self.data_points[seg] | {0} if x <= r and x % 2 == 0)
                    if cur and start < cur[1]: cur[1] = r + 4
                    else: cur = [start, r + 4]; self.ptr_structs[seg].append(cur)
                for a, b in self.ptr_structs[seg]: self.spans[(seg, a)] = b; self.data_points[seg] |= {a, b}
        for obj in p.objects:
            # data the compiler itself emits for the object's functions comes first in the segment;
            # the object then defines what follows up to an even address, where the data unit starts
            n = obj.get('own_blob')
            if n:
                seg = obj['data']; self.data_points[seg] |= {0, n}
                obj['own_start'] = n
                obj['own_end'] = n if n % 2 == 0 else min(x for x in self.data_points[seg] if x > n and x % 2 == 0)
                self.data_points[seg].add(obj['own_end'])
                # those few bytes have no symbol of their own: the code names them from the
                # data unit's first symbol (near data: no relocation records the difference)
                if obj['own_end'] > n: self.fillers[('int', seg, n)] = f'd{seg:02}_{n:04x}_own'
                for x in list(self.data_points[seg]):
                    if n <= x < obj['own_end']: self.swallow[(seg, x)] = n
                    elif x < n: self.swallow[(seg, x)] = obj['own_end']
        for (seg, a), b in self.spans.items():
            for x in list(self.data_points[seg]):
                if a < x < b: self.swallow[(seg, x)] = a
        # a name a shard gives an address inside a pointer (a structure the shard lays out a
        # little differently from the original): reached from the pointer's own symbol
        for r in ne.rels:
            if not ne.segs[r['seg'] - 1]['code']:
                for x in (r['off'] + 1, r['off'] + 2, r['off'] + 3):
                    if x in self.data_points[r['seg']]:
                        self.swallow[(r['seg'], x)] = r['off']; self.note(f'{r["seg"]}:{x:04x} is named inside the pointer at {r["off"]:04x}')
        # where the original's segment-selector relocations point, per function
        starts = collections.defaultdict(list)
        for (seg, off) in self.fn_name: starts[seg].append(off)
        self.fn_bases = {}
        for obj in p.objects:
            if obj.get('code') is None: continue
            seg, lo, hi = obj['code']
            offs = sorted(o for o in starts[seg] if lo <= o < hi)
            for i, o in enumerate(offs):
                end = offs[i + 1] if i + 1 < len(offs) else hi
                bases = collections.defaultdict(set)
                for r in ne.rels:
                    # (the object's own segment is named as a segment, not through a symbol)
                    if r['seg'] == seg and o <= r['off'] < end and r['type'] == 2 and r['target'][0] == 'int' and r['target'][1] != obj['data']:
                        bases[r['target'][1]].add(r['target'][2])
                self.fn_bases[(seg, o)] = bases
        report = []; self.obj_used = {}
        for obj, shards in tus:
            report.append(self.emit_code_tu(obj, shards))
        for obj in p.objects:
            # a function's static variable has no name outside its object
            if not obj.get('own_static_end'): continue
            for other, names in self.obj_used.items():
                bad = [n for n in names if other != obj['name'] and re.fullmatch(r'd%02d_[0-9a-f]{4}' % obj['data'], n) and int(n[4:], 16) < obj['own_static_end']]
                if bad: raise ValueError(f'{other} names static variables of {obj["name"]}: {bad}')
        # the data units are written as typed C: the types are the ones the code units
        # (just written) declare each address with, and the types of the named literals
        self.type_db = typed_data.TypeDB(int_size=2, default_pack=1)
        for obj in p.objects:
            if obj.get('code') is not None:
                self.type_db.read((out / f'{obj["name"]}.C').read_text(encoding='latin1'))
        self.type_db.read('\n'.join(list(getattr(p, 'data_types', ())) + self.type_views))
        self.literal_types = {(seg, off): kind for places in getattr(p, 'literals', {}).values()
                              for seg, off, kind in places.values()}
        self.data_stats = {}; self.data_items = {}; self.data_units = {}
        for obj in p.objects:
            if obj.get('data') is not None: self.emit_data_tu(obj)
        self.note('data units written as: ' + ', '.join(
            f'{k} {self.data_stats[k]} bytes in {self.data_items[k]}' for k in typed_data.ORDER if k in self.data_stats))
        (out / 'GENERATE.LOG').write_text('\n'.join(self.log) + '\n')
        (out / 'FUNCTIONS.JSON').write_text(json.dumps({v: list(k) for k, v in sorted(self.fn_name.items())}, indent=0))
        return report

    FLOAT_RE = re.compile(r'(?<![\w.])(\d+\.\d*(?:[eE][-+]?\d+)?[fFlL]?|\.\d+(?:[eE][-+]?\d+)?[fFlL]?|\d+[eE][-+]?\d+[fFlL]?)(?![\w.])')

    def fn_literals(self, addr):
        return getattr(self.p, 'literals', {}).get(self.fn_name.get((addr[1], addr[2])), {})

    def replace_literals(self, addr, text):
        """String and floating literals of a function that the project lists become references
        to the data unit's object at the literal's original address: the compiler would otherwise
        collect them at the start of the object's data, where the original does not have them."""
        lits = self.fn_literals(addr)
        for old, new in getattr(self.p, 'rewrites', {}).get(self.fn_name.get((addr[1], addr[2])), ()):
            if text.count(old) != 1: raise ValueError(f'rewrite of {old!r}: {text.count(old)} places')
            text = text.replace(old, new)
        if not lits: return text
        seen = set(); out = []

        def ref(tok):
            seg, off, ctype = lits[tok]; seen.add(tok)
            canon = self.canonical(('int', seg, off))
            if ctype == 'char': return f'((char *)&{canon})'
            return f'(*({ctype} *)&{canon})'
        for k, a, b in tokens(text):
            t = text[a:b]
            if k == 'str': out.append(ref(t) if t in lits else t)
            elif k in ('comment', 'chr', 'ws', 'pp'): out.append(t)
            else: out.append(t)
        text = ''.join(out)
        # floating constants: outside comments and strings
        parts = []; pos = 0
        for k, a, b in tokens(text):
            if k in ('comment', 'str', 'chr'):
                parts.append(self.FLOAT_RE.sub(lambda m: ref(m.group(1)) if m.group(1) in lits else m.group(0), text[pos:a])); parts.append(text[a:b]); pos = b
        parts.append(self.FLOAT_RE.sub(lambda m: ref(m.group(1)) if m.group(1) in lits else m.group(0), text[pos:]))
        text = ''.join(parts)
        missing = set(lits) - seen
        if missing: raise ValueError(f'{self.fn_name[(addr[1], addr[2])]}: literals not found: {sorted(missing)}')
        return text

    def option_block(self, opts):
        lines = list(self.p.reset_pragmas)
        for o in opts:
            m = OPT_RE.match(o)
            if m and self.p.functions_unaligned:
                # the shared header leaves word alignment on; in a function that only pads switch
                # tables, by the parity of an offset the compiler has before it shortens jumps
                flags = [f for f in m.group(1).split() if f not in ('-a', '-a-')]
                if not flags: continue
                o = '#pragma option ' + ' '.join(flags)
            elif self.p.functions_unaligned and 'pack' in o: continue
            lines.append(o)
        # drop consecutive duplicates only
        res = []
        for l in lines:
            if not res or res[-1] != l: res.append(l)
        return '\n'.join(res)

    def emit_code_tu(self, obj, shards):
        p = self.p; ne = self.ne; own_seg = obj['data']
        L = [f'/* {obj["name"]}.C: generated by gen/wholedll.py from the verified shards.  Do not edit.',
             f' * Original code {obj["code"][0]}:{obj["code"][1]:04X}-{obj["code"][2]:04X}, data segment {obj["data"]}. */']

        def macro_params(text):
            m = re.match(r'\s*#\s*define\s+\w+\(([^)]*)\)', text)
            return frozenset(x.strip() for x in m.group(1).split(',')) if m else frozenset()
        # pass 1: which names does this translation unit use, and from which shard
        used = {}; fns = []; fn_used = {}; macro_used = {}; macro_names = set(); self.tu_renames = set()
        self.type_alias = {}; self.type_alias_decls = []
        for sh, mine in shards:
            typenames = sh.typedefs | p.sdk_typenames
            words = set()
            for f in mine: words |= set(re.findall(r'[A-Za-z_]\w*', f['text']))
            macros = [(re.match(r'\s*#\s*(?:define|undef)\s+(\w+)', t).group(1), t) for k, t in sh.declstream if k == 'macro']
            grew = True
            while grew:                  # macros used by macros
                grew = False
                for mname, t in macros:
                    if mname in words:
                        more = set(re.findall(r'[A-Za-z_]\w*', t)) - words
                        if more: words |= more; grew = True
            sh._macros = {mname for mname, t in macros if mname in words}
            for kind, text in sh.declstream:
                if kind == 'macro' and re.match(r'\s*#\s*(?:define|undef)\s+(\w+)', text).group(1) in sh._macros:
                    self.rewrite(sh, text.strip()[1:], macro_params(text), True, macro_used)
            for c, users in macro_used.items(): used.setdefault(c, []).extend(users)
            macro_names |= set(macro_used); macro_used = {}
            for f in mine:
                shadows = cdecl.function_locals(strip_comments(f['head']), f['text'][len(f['head']):], typenames)
                clash = shadows & (set(sh.aliases) | sh.typedefs)
                if clash: self.note(f'{obj["name"]} {self.fn_name[(f["addr"][1], f["addr"][2])]}: locals shadow shard names {sorted(clash)}')
                mine_used = {}
                self.rewrite(sh, f['text'], shadows, True, mine_used, None, self.fn_bases.get((f['addr'][1], f['addr'][2])))
                for tok, (lseg, loff, ltype) in self.fn_literals(f['addr']).items():
                    # a literal the original keeps at a known place of the data segment
                    mine_used.setdefault(self.canonical(('int', lseg, loff)), []).append(self.anchor(('int', lseg, loff), lseg != own_seg))
                for c, users in mine_used.items():
                    used.setdefault(c, []).extend(users); fn_used.setdefault(c, set()).add((f['addr'][1], f['addr'][2]))
                fns.append((f['addr'], sh, f, shadows))
            # a kernel variable the shard declares under its real name can be reached by SDK macros too
            for name, al in sh.aliases.items():
                if al['kind'] == 'data' and al['addr'][0] == 'imp' and name == self.canonical(al['addr']) and name not in getattr(p, 'never_rename', ()):
                    used.setdefault(name, []).insert(0, al)
        fns.sort(key=lambda x: x[0])
        # pass 2: one declaration per address: the first shard's own, others cast to their type
        defined_here = {}
        for sh, mine in shards:
            for name, f in sh.funcs.items():
                defined_here[self.fn_name[(f['addr'][1], f['addr'][2])]] = sh
        owners = {}; owner_decl = collections.defaultdict(list); neutral = []
        rank = {'ptr': 0, 'obj': 1, 'array': 2}
        for canon in sorted(used):
            users = used[canon]; al0 = users[0]
            if al0['kind'] == 'func':
                if canon in defined_here:
                    # declared by the defining shard's prototype; that shard calls it directly
                    owners[canon] = dict(sh=defined_here[canon], tname=None, kind='func', shape='func',
                                         mk=lambda new, sh=defined_here[canon], c=canon: strip_comments(sh.funcs[c]['head']).strip().replace(c, new, 1) + ';')
                elif al0['addr'][0] == 'imp' and p.known_sdk(canon):
                    owners[canon] = None; continue      # the SDK header declares it
                else:
                    owners[canon] = None; neutral.append(f'extern void far {canon}();')
                continue
            shapes = {u['shape'] for u in users}
            wrong = lambda u: u['addr'][0] == 'int' and u['far'] == (u['addr'][1] == own_seg)
            pick = min(users, key=lambda u: (u['sh'] is None, u['addr'][0] == 'imp' and u['name'] != canon, wrong(u), rank[u['shape']]))
            if len({u['shape'] for u in users if u['sh'] is not None}) > 1: self.note(f'{obj["name"]}: {canon} is seen as {sorted(shapes)}; declared as {pick["shape"]}')
            if getattr(p, 'data_unit_owns', False) and pick['addr'][0] == 'int' and pick['addr'][1] == own_seg:
                # The object's own data segment is defined by the data unit, which this unit
                # includes: the data unit's declaration is the symbol's, and every shard reaches
                # it as its own type.  The shards' types are kept for typing the data unit.
                self.far_points[(pick['addr'][1], pick['addr'][2])] = pick['far']
                for u in users:
                    if u['sh'] is not None:
                        view = self.rewrite(u['sh'], u['mk'](canon), aliases=False)
                        if view not in self.type_views: self.type_views.append(view)
                pick = dict(kind='data', addr=pick['addr'], far=pick['far'], shape='array', name=None, sh=None, tname=None,
                            mk=lambda new: '')
            owners[canon] = pick
            if pick['sh'] is not None: owner_decl[pick['sh'].id].append((canon, pick))
            fars = {u['far'] for u in users}
            if len(fars) > 1: self.note(f'{obj["name"]}: {canon} is declared both near and far by its users; {"far" if pick["far"] else "near"} kept')
            if pick['sh'] is None: owner_decl[None].append((canon, pick))
            if pick['addr'][0] == 'int' and pick['far'] == (pick['addr'][1] == own_seg):
                self.note(f'{obj["name"]}: {canon} is {"far" if pick["far"] else "near"} but lies in segment {pick["addr"][1]} (own {own_seg})')
        statics = self.own_statics(obj, owners, fn_used, macro_names)
        self.obj_used[obj['name']] = set(used)
        # head: SDK headers, with the kernel variables the module declares itself renamed away
        renames = []; includes = []
        for sh, _ in shards:
            for r in sh.sdk_renames:
                if r not in renames: renames.append(r)
            for inc in sh.includes:
                if inc not in includes: includes.append(inc)
        for canon, al in sorted((c, a) for c, a in owners.items() if a and a['kind'] == 'data' and a['addr'][0] == 'imp'):
            if canon not in renames and canon not in getattr(p, 'never_rename', ()): renames.append(canon)
        for r in p.always_rename:
            if r not in renames: renames.append(r)
        self.tu_renames = set(renames)
        L += [f'#define {r} sdk_{r}' for r in renames] + p.pre_include + includes + list(getattr(p, 'post_include', ())) + [f'#undef {r}' for r in renames]
        if neutral:
            L.append('\n/* functions of other objects: each shard calls them through its own prototype type */')
            L += neutral
        if owner_decl[None]:
            L.append('\n/* symbols the code reaches only with an offset */')
            L += [x for x in (al['mk'](canon) for canon, al in owner_decl[None]) if x]
        # declaration sections
        for sh, mine in shards:
            L.append(f'\n/* ---- {sh.id}: types and declarations ---- */')
            L += p.reset_align
            late = []
            for kind, text in sh.declstream:
                if kind == 'pp': L.append(text)
                elif kind == 'macro':
                    if re.match(r'\s*#\s*(?:define|undef)\s+(\w+)', text).group(1) in sh._macros:
                        late.append('#' + self.rewrite(sh, text.strip()[1:], macro_params(text), True, None, owners))
                elif kind == 'decl': L.append(self.rewrite(sh, text.strip(), aliases=False))
                elif kind == 'aliasdecl': L.append(self.rewrite(sh, sh.aliases[text]['td'], aliases=False))
                elif kind == 'ownproto':
                    f = sh.funcs[text]
                    L.append(self.rewrite(sh, strip_comments(f['head']).strip(), aliases=False) + ';')
            if owner_decl[sh.id]:
                L.append(f'/* addresses first named by {sh.id}: declared with its types */')
                for canon, al in owner_decl[sh.id]:
                    if canon not in statics and canon not in getattr(p, 'never_rename', ()): L.append(self.rewrite(sh, al['mk'](canon), aliases=False))
            sh._late = late
        marker = len(L)
        L.append('\n/* macros of the shards */')
        for sh, mine in shards: L += sh._late
        # functions
        for addr, sh, f, shadows in fns:
            L.append(f'\n/* {addr[1]}:{addr[2]:04X}  ({sh.id}) */')
            L.append(self.option_block(f['opts']))
            text = self.rewrite(sh, f['text'], shadows, True, None, owners, self.fn_bases.get((addr[1], addr[2])))
            text = self.replace_literals(addr, text)
            local = [c for c in sorted(statics) if statics[c] == (addr[1], addr[2])]
            if local:
                # the function's own static variables, in the order of their offsets
                at = text.index('{') + 1
                decls = ''.join('\n static ' + self.rewrite(owners[c]['sh'], owners[c]['mkdef'](c), aliases=False).strip() for c in local)
                text = text[:at] + decls + text[at:]
            L.append(text)
        if self.type_alias_decls:
            L[marker:marker] = ['\n/* differently typed views of an address: further symbols at the same place */'] + self.type_alias_decls
        if obj.get('own_blob'):
            a, b = obj['own_start'], obj['own_end']
            if b > a:
                rows = ', '.join(f"'\\x{v:02x}'" for v in ne.segs[own_seg - 1]['data'][a:b])
                L.append(f'\n/* Data segment {own_seg}, offsets {a:04X}-{b:04X}: after the {a} bytes the compiler emits for the'
                         f'\n * functions above, up to the even offset where {obj["dname"]}.C continues. */')
                L.append(f'char d{own_seg:02}_{a:04x}_own[{b - a}] = {{ {rows} }};')
        elif obj.get('own_end'):
            L += self.own_definitions(obj, owners, statics)
        text = '\n'.join(L) + '\n'
        if getattr(p, 'ds_symbol', False):
            # A constant offset in the object's own data segment (a string literal of the original
            # source) is an address the linker fills in: the compiler cuts its code records by the
            # places it leaves for the linker, and TLINK lists relocations record by record.
            base = obj.get('own_end', 0); n = [0]; syms = self.ds_syms.setdefault(own_seg, {})
            cuts = sorted(x for x in self.data_points[own_seg] | {base} if x >= base and x % 2 == 0 and (own_seg, x) not in self.swallow)

            def ds(m):
                k = int(m.group(1), 0)
                if not base <= k < ne.segs[own_seg - 1]['size']: raise ValueError(f'{obj["name"]}: MK_FP(_DS, {k:#x}) is outside {obj["dname"]}.C')
                n[0] += 1
                # (the compiler folds a constant into a symbol's address only below 0x8000)
                at = base if k - base < 0x8000 else max(x for x in cuts if x <= k)
                assert k - at < 0x8000
                syms[at] = f'd{own_seg:02}_ds' if at == base else f'd{own_seg:02}_ds_{at:04x}'
                return f'((void far *)({syms[at]} + {k - at:#x}))'
            text = re.sub(r'\bMK_FP\(\s*_DS\s*,\s*(0[xX][0-9a-fA-F]+|\d+)\s*\)', ds, text)
            if '_DS' in text: raise ValueError(f'{obj["name"]}: a use of _DS that is not a constant address')
            if n[0]:
                at = text.index('\n/* ---- ')
                text = (text[:at] + f'\n/* data segment {own_seg} from offset {base:04X} ({obj["dname"]}.C), addressed through DS: {n[0]} places */\n'
                        + ''.join(f'extern char near {s}[];\n' for _, s in sorted(syms.items())) + text[at:])
        (p.out / f'{obj["name"]}.C').write_text(text, encoding='latin1')
        return dict(object=obj['name'], functions=len(fns), shards=[sh.id for sh, _ in shards])

    def emit_data_tu(self, obj):
        p = self.p; ne = self.ne; segn = obj['data']; seg = ne.segs[segn - 1]
        data = seg['data']; size = seg['size']
        first = obj.get('own_end', 0)
        pts = sorted(x for x in self.data_points[segn] | {0, first} if first <= x < size and (segn, x) not in self.swallow)
        rel = {r['off']: r for r in ne.rels if r['seg'] == segn}
        structs = dict(self.ptr_structs[segn])
        aliases = False
        L = [f'/* {obj["dname"]}.C: generated by gen/wholedll.py.  Do not edit.',
             f' * Data segment {segn} of the original ({size} bytes, {len(rel)} pointers), as C initialisers.',
             ' * Each object is named for its offset; pointers name their targets.  Text is written as',
             ' * string literals and declared objects with their declared types (gen/typed_data.py). */']
        decl = []; body = []; ext = set()
        # every object that holds no pointer: text as string literals, declared objects with
        # their declared types, zero storage as such (typed_data.py); the tables the project
        # marks opaque stay byte arrays
        program = typed_data.Program(lambda x, y: data[x:y], {}, lambda x: f'd{segn:02}_{x:04x}', aligned=False, word=2)
        program.stats, program.items = self.data_stats, self.data_items
        program.plain_pointers = True     # this compiler warns about a structure it only sees a pointer to
        unit = typed_data.Unit(program, pack_option=lambda n: '#pragma option -a' + ('-' if n == 1 else ''))
        self.data_units[segn] = unit
        unit.trusted = set(getattr(p, 'trusted_structs', ()))     # structures the project itself gives
        opaque = [(lo, hi) for sg, lo, hi in getattr(p, 'opaque_data', ()) if sg == segn]
        typed = {}
        # A run of pointer cells and the bytes between them, up to the next address that has a
        # name or is pointed at, is one object: the table the code units declare there, or a
        # table of records of the shape the cells show.  Its pointers name their targets.
        for off, r in rel.items():
            t = r['target']
            if t[0] == 'int' and ne.segs[t[1] - 1]['code']:
                fn = self.fn_name.get((t[1], t[2]))
                if fn is None: raise ValueError(f'data {segn}:{off:04x} points into code {t[1]}:{t[2]:04x}, not a function start')
                program.relocs[off] = typed_data.Target('code', fn, f'extern void far {fn}();')
            elif t[0] == 'int':
                program.relocs[off] = typed_data.Target('lazy', lambda t=t: self.data_address(segn, t, ext, first))
            else:
                fn = p.import_name(t[1], t[2])
                program.relocs[off] = typed_data.Target('code', fn, f'extern void far {fn}();')
        cell_only = self.site_points[segn] - self.name_points[segn] - {0, first}
        is_opaque = lambda x: any(lo <= x < hi for lo, hi in opaque)
        merged = set()
        if getattr(p, 'typed_tables', True):
            for i, a in enumerate(pts):
                if a in merged or a in structs or is_opaque(a): continue
                j = i + 1
                while j < len(pts) and pts[j] in cell_only and not is_opaque(pts[j]) \
                        and pts[j] not in self.ds_syms.get(segn, {}) and (segn, pts[j]) not in self.alias_syms: j += 1
                end = pts[j] if j < len(pts) else size
                if not any(a <= r < end for r in rel): continue
                typed[a] = unit.add(f'd{segn:02}_{a:04x}', a, end, self.data_hints(segn, a))
                merged |= set(pts[i + 1:j])
        for i, a in enumerate(pts):
            b = pts[i + 1] if i + 1 < len(pts) else size
            if a in structs or a in rel or a in merged or a in typed: continue
            name = f'd{segn:02}_{a:04x}'
            if is_opaque(a): typed[a] = unit.keep([typed_data.Raw(name, a, b - a)])
            else: typed[a] = unit.add(name, a, b, self.data_hints(segn, a))
        unit.atoms.sort(key=lambda atom: atom.addr)
        unit.resolve()
        for i, a in enumerate(pts):
            if a in merged: continue
            b = pts[i + 1] if i + 1 < len(pts) else size
            name = f'd{segn:02}_{a:04x}'
            more = [self.ds_syms[segn][a]] if a in self.ds_syms.get(segn, {}) else []
            for alias in more + sorted(self.alias_syms.get((segn, a), ())):
                # further names of this address: objects of no size
                assert a % 2 == 0
                if not aliases: body.append('struct wd_alias { int :0; };'); aliases = True
                body.append(f'struct wd_alias {alias} = {{0}};')
            if a in typed:
                for atom in typed[a]:
                    decl.append(atom.forward(unit)); body.append(atom.define(unit)); unit.count(atom.category, atom)
                continue
            if a in structs:
                assert b == structs[a], (segn, hex(a), hex(b))
                members = []; vals = []; pos = a
                for r in sorted(x for x in rel if a <= x < b):
                    if r > pos:
                        members.append(f'unsigned char b{pos:04x}[{r - pos}];')
                        vals.append('{ ' + ', '.join(f'0x{v:02x}' for v in data[pos:r]) + ' }')
                    t = rel[r]['target']
                    if t[0] == 'int' and ne.segs[t[1] - 1]['code']:
                        fn = self.fn_name.get((t[1], t[2]))
                        if fn is None: raise ValueError(f'data {segn}:{r:04x} points into code {t[1]}:{t[2]:04x}, not a function start')
                        ext.add(f'extern void far {fn}();'); members.append(f'void (far *p{r:04x})();'); vals.append(fn)
                    elif t[0] == 'int':
                        members.append(f'void far *p{r:04x};'); vals.append(self.data_target(segn, t, ext, first))
                    else:
                        fn = p.import_name(t[1], t[2])
                        ext.add(f'extern void far {fn}();'); members.append(f'void (far *p{r:04x})();'); vals.append(fn)
                    pos = r + 4
                if b > pos:
                    members.append(f'unsigned char b{pos:04x}[{b - pos}];')
                    vals.append('{ ' + ', '.join(f'0x{v:02x}' for v in data[pos:b]) + ' }')
                body.append(f'/* pointers at odd offsets: one packed structure */\nstruct {name}_t {{ ' + ' '.join(members) + f' }};\nstruct {name}_t {name} = {{\n  ' + ',\n  '.join(vals) + '\n};')
                continue
            if a in rel:
                assert b - a == 4, (segn, hex(a), b - a)
                t = rel[a]['target']
                if t[0] == 'int' and ne.segs[t[1] - 1]['code']:
                    fn = self.fn_name.get((t[1], t[2]))
                    if fn is None: raise ValueError(f'data {segn}:{a:04x} points into code {t[1]}:{t[2]:04x}, not a function start')
                    ext.add(f'extern void far {fn}();')
                    decl.append(f'extern void (far *{name})();'); body.append(f'void (far *{name})() = {fn};')
                elif t[0] == 'int':
                    decl.append(f'extern void far *{name};'); body.append(f'void far *{name} = {self.data_target(segn, t, ext, first)};')
                else:
                    fn = p.import_name(t[1], t[2])
                    ext.add(f'extern void far {fn}();')
                    decl.append(f'extern void (far *{name})();'); body.append(f'void (far *{name})() = {fn};')
                continue
            assert not any(a < r < b for r in rel), (segn, hex(a))
            for atom in typed[a]:
                decl.append(atom.forward(unit)); body.append(atom.define(unit)); unit.count(atom.category, atom)
        if first: L.insert(2, f' * Offsets 0000-{first:04X} are defined by {obj["name"]}.C, which names them before it defines them.')
        externs = sorted(ext | set(unit.externs))
        if obj.get('included'):
            # The code unit includes this unit (the original compiled code and this data segment
            # as one module): {dname}.H declares the objects ahead of the functions, {dname}.C
            # defines them after.  An object the code reaches through a far pointer is `far`.
            fars = sorted(f'd{sg:02}_{off:04x}' for (sg, off), far in self.far_points.items() if sg == segn and far)
            mark = re.compile(r'(?<=[ *])(' + '|'.join(fars or ['\x00']) + r')(?=(?:\[[^\]]*\])*\s*(?:=|;))')
            decl = [mark.sub(r'far \1', x) for x in decl]; body = [mark.sub(r'far \1', x) for x in body]
            known = lambda line: re.match(r'extern void far (\w+)\(\);$', line) and \
                (re.match(r'extern void far (\w+)\(\);$', line).group(1) in set(self.fn_name.values()) or p.known_sdk(re.match(r'extern void far (\w+)\(\);$', line).group(1)))
            externs = [x for x in externs if not known(x)]
            # structure tags of the data unit are its own: the code unit has the shards' tags
            tag = re.compile(r'\bstruct (?!d\d\d_)(\w+)')
            own_tag = lambda lines: [tag.sub(lambda m: f'struct d{segn:02}_{m.group(1)}', x) for x in lines]
            types = own_tag(unit.types()); decl = own_tag(decl); body = own_tag(body)
            H = [f'/* {obj["dname"]}.H: generated by gen/wholedll.py.  Do not edit.',
                 f' * Declarations of data segment {segn} ({obj["dname"]}.C), read by {obj["name"]}.C ahead of its functions. */']
            (p.out / f'{obj["dname"]}.H').write_text('\n'.join(H + externs + types + decl) + '\n')
            L.insert(2, f' * {obj["name"]}.C includes this file after its functions; the declarations are in {obj["dname"]}.H.')
            L += [''] + body
        else:
            L += externs + unit.types() + decl + [''] + body
        for why in unit.notes:
            if 'character storage' not in why: self.note(f'{obj["dname"]}: {why}')
        (p.out / f'{obj["dname"]}.C').write_text('\n'.join(L) + '\n')

    def data_address(self, segn, t, ext, first):
        """(C expression, it is a char pointer) for data address t, written in the unit of segment segn."""
        b = self.swallow.get((t[1], t[2]), t[2]); delta = t[2] - b
        tn = f'd{t[1]:02}_{b:04x}'
        own_end = next((o.get('own_end', 0) for o in self.p.objects if o.get('data') == t[1]), 0)
        is_char = True
        if t[1] != segn or b < first or (first == 0 and b < own_end): ext.add(f'extern char far {tn}[];')
        else:
            atom = self.data_units[segn].p.find(b)
            if atom is not None and atom.addr == b:
                is_char = atom.is_char
                if not atom.is_array: tn = '&' + tn
        return (tn, is_char) if not delta else (f'(char *){tn} + {delta}', True)

    def data_hints(self, segn, a):
        """Types the code units declare for a data address, the most telling first."""
        kinds = list(self.type_db.decls.get(f'd{segn:02}_{a:04x}', ()))
        literal = self.literal_types.get((segn, a))
        if literal == 'float': kinds.insert(0, ('flt', 'float', 4))
        elif literal == 'double': kinds.insert(0, ('flt', 'double', 8))
        return typed_data.order_hints(kinds)

    def data_target(self, segn, t, ext, first):
        """C initialiser for a far pointer to data address t, written in the unit of segment segn."""
        b = self.swallow.get((t[1], t[2]), t[2]); delta = t[2] - b
        tn = f'd{t[1]:02}_{b:04x}'
        own_end = next((o.get('own_end', 0) for o in self.p.objects if o.get('data') == t[1]), 0)
        if t[1] != segn or b < first or (first == 0 and b < own_end): ext.add(f'extern char far {tn}[];')
        else:
            # defined in this unit with a type of its own: an object that is no array is named by its address
            atom = self.data_units[segn].p.find(b)
            if atom is not None and atom.addr == b and not atom.is_array: tn = '&' + tn
        return f'(void far *){tn}' if not delta else f'(void far *)((char far *){tn} + {delta})'

    # ---- typed definitions of the data a code unit defines itself
    def sizeof_spec(self, sh, spec_toks):
        words = [t[3] for t in spec_toks if t[3] not in cdecl.STORAGE and t[3] not in cdecl.QUALS]
        for w in words:
            if w in sh.typedef_decl:
                d, dd, aligned = sh.typedef_decl[w]
                return self.fields(sh, d, dd, aligned)
        if any(w in cdecl.TAGKW for w in words): raise ValueError(f'untyped struct in {words}')
        if 'char' in words: return [(0, 1, 'int')], 1
        if 'long' in words: return [(0, 4, 'int')], 4
        if 'double' in words or 'float' in words: raise ValueError('floating data')
        return [(0, 2, 'int')], 2

    def fields(self, sh, d, dd, aligned=False):
        """Flat scalar layout [(offset, size, kind)] and size of one declared object (arrays expanded;
        an unsized array gives one element)."""
        text = d.text
        before = [t[3] for t in sig(text[dd['a']:dd['na']])]
        after = text[dd['nb']:dd['b']]
        if '*' in before or after.strip().startswith(')'):
            near = 'near' in before and before.index('near') > max(i for i, t in enumerate(before) if t == '*') - 2 and False
            el, size = [(0, 4, 'ptr')], 4
        else:
            body = None
            toks = d.spec_toks
            for i, t in enumerate(toks):
                if t[3] == '{':
                    depth = 0
                    for j in range(i, len(toks)):
                        if toks[j][3] == '{': depth += 1
                        elif toks[j][3] == '}':
                            depth -= 1
                            if depth == 0: body = text[toks[i][2]:toks[j][1]]; break
                    break
            if body is not None:
                el = []; size = 0
                for member in body.split(';'):
                    if not member.strip(): continue
                    md = Decl(member + ';')
                    for mdd in md.decls:
                        f, n = self.fields(sh, md, mdd, aligned)
                        if aligned and size % 2 and not (n == 1 or all(x[1] == 1 for x in f)): size += 1
                        el += [(size + o, sz, k) for o, sz, k in f]; size += n
                if aligned and size % 2: size += 1
            else:
                el, size = self.sizeof_spec(sh, d.spec_toks)
        dims = [x for x in re.findall(r'\[([^\]]*)\]', after)]
        for dim in reversed(dims):
            if not dim.strip(): continue
            n = int(eval(dim, {'__builtins__': {}}))
            el = [(i * size + o, sz, k) for i in range(n) for o, sz, k in el]; size *= n
        return el, size

    def own_statics(self, obj, owners, fn_used, macro_names):
        """The leading zero variables of the object's data segment that one function alone uses:
        {name: function address}.  They are written as static variables of that function, with no
        initial value: the compiler then places them in front of the initialised data, in the
        order of the functions, and starts the data record of what follows at its first byte
        (which decides the order of the relocation records of the linked segment)."""
        end = obj.get('own_static_end')
        if not end: return {}
        segn = obj['data']; data = self.ne.segs[segn - 1]['data']
        pts = sorted(x for x in self.data_points[segn] | {0} if x < end)
        res = {}; last = None
        for i, a in enumerate(pts):
            b = pts[i + 1] if i + 1 < len(pts) else end
            name = f'd{segn:02}_{a:04x}'; own = owners.get(name)
            fns = fn_used.get(name, set())
            if own is None or own['sh'] is None or own['far'] or len(fns) != 1 or name in macro_names:
                raise ValueError(f'{name}: not a variable of one function ({sorted(fns)})')
            if any(data[a:b]): raise ValueError(f'{name}: a static variable with a value')
            el, size = self.fields(own['sh'], own['d'], own['dd'])
            if size != b - a: raise ValueError(f'{name}: {size} bytes declared, {b - a} in the segment')
            fn = next(iter(fns))
            if last is not None and fn < last: raise ValueError(f'{name}: out of the order of the functions')
            last = fn; res[name] = fn
        return res

    def own_definitions(self, obj, owners, statics=()):
        """Definitions, after the functions, of the leading part of the object's data segment."""
        p = self.p; ne = self.ne; segn = obj['data']; seg = ne.segs[segn - 1]; data = seg['data']
        end = obj['own_end']; far_from = obj.get('own_far_from', end)
        rel = {r['off']: r for r in ne.rels if r['seg'] == segn}
        pts = sorted(x for x in self.data_points[segn] | {0} if obj.get('own_start', 0) <= x < end and (segn, x) not in self.swallow)
        L = [f'\n/* The object\'s own variables, offsets {obj.get("own_start", 0):04X}-{end:04X} of data segment {segn}.  The original',
             ' * defines them after it has named them, so its code reaches some of them through a',
             ' * segment load; they are defined here, after the functions, for the same reason. */']
        ext = []
        for i, a in enumerate(pts):
            b = pts[i + 1] if i + 1 < len(pts) else end
            name = f'd{segn:02}_{a:04x}'; far = a >= far_from
            if name in statics: continue
            own = owners.get(name)
            if own is None or own['sh'] is None:
                assert not any(a <= r < b for r in rel), (segn, hex(a))
                rows = ', '.join(f'0x{v:02x}' for v in data[a:b])
                L.append(f'unsigned char {"far " if far else ""}{name}[{b - a}] = {{ {rows} }};'); continue
            if own['far'] != far: raise ValueError(f'{name}: declared {"far" if own["far"] else "near"} but defined {"far" if far else "near"}')
            sh = own['sh']
            el, size = self.fields(sh, own['d'], own['dd'])
            if (b - a) % size: raise ValueError(f'{name}: {b - a} bytes do not hold objects of {size}')
            count = (b - a) // size
            vals = []
            for k in range(count):
                covered = 0
                for o, sz, kind in el:
                    at = a + k * size + o
                    if kind == 'ptr' and at in rel:
                        t = rel[at]['target']
                        if t[0] == 'int' and ne.segs[t[1] - 1]['code']: vals.append(self.fn_name[(t[1], t[2])])
                        elif t[0] == 'int':
                            tb = self.swallow.get((t[1], t[2]), t[2]); tn = f'd{t[1]:02}_{tb:04x}'
                            decl = f'extern char {"far " if t[1] != segn else ""}{tn}[];'
                            if tn not in owners and decl not in ext: ext.append(decl)
                            vals.append(f'(void far *){tn}' if tb == t[2] else f'(void far *)((char far *){tn} + {t[2] - tb})')
                        else: vals.append(p.import_name(t[1], t[2]))
                    else:
                        assert not any(at <= r < at + sz for r in rel), (name, hex(at))
                        v = int.from_bytes(data[at:at + sz], 'little')
                        vals.append(('(void far *)' if kind == 'ptr' and v else '') + (f'0x{v:x}' + ('L' if sz == 4 else '') if v else '0'))
                    covered += sz
                if covered != size and any(data[a + k * size + x] for x in range(size) if not any(o <= x < o + sz for o, sz, _ in el)):
                    raise ValueError(f'{name}: padding is not zero')
            text = self.rewrite(sh, own['mkdef'](name), aliases=False).rstrip().rstrip(';')
            if count == 1 and own['shape'] != 'array': L.append(f'{text} = {vals[0]};')
            else:
                rows = [', '.join(vals[j:j + 14]) for j in range(0, len(vals), 14)]
                L.append(f'{text} = {{\n  ' + ',\n  '.join(rows) + '\n};')
        return ext + L
