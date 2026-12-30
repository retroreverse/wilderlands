"""Small C declaration helpers for the whole-DLL source generator.

Nothing here understands C fully.  It handles the declaration shapes the shards use
(ANSI prototypes, typedefs, struct/union/enum definitions, extern objects) and fails
loudly on anything else.
"""
from csplit import tokens

MODS = {'far', 'near', 'huge', 'cdecl', 'pascal', 'interrupt', '_loadds', '_export', '_saveregs',
        '_far', '_near', '_huge', '_cdecl', '_pascal', '_interrupt', '_fastcall',
        '__far', '__near', '__huge', '__cdecl', '__pascal', '__loadds', '__export', '__interrupt',
        '_seg', '_ss', '_cs', '_ds', '_es'}
QUALS = {'const', 'volatile'}
TYPEKW = {'void', 'char', 'short', 'int', 'long', 'signed', 'unsigned', 'float', 'double'}
STORAGE = {'extern', 'static', 'typedef', 'register', 'auto'}
TAGKW = {'struct', 'union', 'enum'}
STMTKW = {'return', 'goto', 'if', 'else', 'while', 'for', 'do', 'switch', 'case', 'break',
          'continue', 'sizeof', 'default'}


def sig(src):
    """Significant tokens of src as (kind, start, end, text)."""
    return [(k, a, b, src[a:b]) for k, a, b in tokens(src) if k not in ('ws', 'comment', 'pp')]


def split_spec(toks):
    """Index of the first declarator token, storage classes, tag definitions [(kw, tag)]."""
    i = 0; have = False; storage = set(); tagdefs = []
    while i < len(toks):
        k, a, b, t = toks[i]
        if k == 'word':
            if t in STORAGE: storage.add(t); i += 1; continue
            if t in QUALS: i += 1; continue
            if t in TYPEKW: have = True; i += 1; continue
            if t in TAGKW:
                i += 1; tag = None
                if toks[i][0] == 'word': tag = toks[i][3]; i += 1
                if i < len(toks) and toks[i][3] == '{':
                    d = 0
                    while True:
                        if toks[i][3] == '{': d += 1
                        elif toks[i][3] == '}':
                            d -= 1
                            if d == 0: i += 1; break
                        i += 1
                    if tag: tagdefs.append((t, tag))
                have = True; continue
            if t in MODS:
                if have: break
                i += 1; continue
            if not have: have = True; i += 1; continue
            break
        break
    return i, storage, tagdefs


def split_top(toks, sep=','):
    """Split a token list on top-level separators."""
    out = [[]]; d = 0
    for tk in toks:
        t = tk[3]
        if t in '([{': d += 1
        elif t in ')]}': d -= 1
        if t == sep and d == 0: out.append([]); continue
        out[-1].append(tk)
    return out


def declarator_name(toks):
    """(index, name, is_function) of the declared identifier in one declarator's tokens."""
    for i, (k, a, b, t) in enumerate(toks):
        if t == '=': break
        if k == 'word' and t not in MODS and t not in QUALS and not t[0].isdigit():
            isf = i + 1 < len(toks) and toks[i + 1][3] == '('
            return i, t, isf
    return None, None, False


class Decl:
    """One parsed declaration: text, storage, spec text, declarators [(text, name, isfunc, namepos)]."""

    def __init__(self, text):
        self.text = text
        toks = sig(text)
        assert toks and toks[-1][3] == ';', text
        body = toks[:-1]
        i, self.storage, self.tagdefs = split_spec(body)
        self.spec = text[body[0][1]:body[i - 1][2]] if i else ''
        self.spec_toks = body[:i]
        self.decls = []
        if i < len(body):
            for part in split_top(body[i:]):
                if not part: continue
                j, name, isf = declarator_name(part)
                assert name, text
                self.decls.append(dict(text=text[part[0][1]:part[-1][2]], name=name, isfunc=isf,
                                       a=part[0][1], b=part[-1][2], na=part[j][1], nb=part[j][2]))

    def single(self, d, storage=None, newname=None):
        """Text of a one-declarator declaration; storage word and name optionally replaced."""
        spec = self.spec
        if storage is not None:
            words = [t for t in self.spec_toks if not (t[0] == 'word' and t[3] in STORAGE)]
            spec = (self.text[words[0][1]:self.spec_toks[-1][2]] if words else '')
            spec = (storage + ' ' + spec).strip()
        dt = d['text']
        if newname is not None:
            dt = self.text[d['a']:d['na']] + newname + self.text[d['nb']:d['b']]
        return spec + ' ' + dt + ';'


def all_tagdefs(text):
    """Every (kw, tag) that is defined with a body anywhere in text."""
    toks = sig(text); out = []
    for i, (k, a, b, t) in enumerate(toks):
        if t in TAGKW and i + 2 < len(toks) and toks[i + 1][0] == 'word' and toks[i + 2][3] == '{':
            out.append((t, toks[i + 1][3]))
    return out


def enum_constants(text):
    toks = sig(text); out = []; i = 0
    while i < len(toks):
        if toks[i][3] == 'enum':
            j = i + 1
            if toks[j][0] == 'word': j += 1
            if j < len(toks) and toks[j][3] == '{':
                j += 1; expect = True
                while toks[j][3] != '}':
                    if expect and toks[j][0] == 'word': out.append(toks[j][3]); expect = False
                    if toks[j][3] == ',': expect = True
                    j += 1
            i = j
        i += 1
    return out


def function_locals(head, body, typenames):
    """Names declared as parameters or block-scope objects of a function definition."""
    names = set()
    ht = sig(head)
    # parameter list: the last top-level parenthesised group of the head
    d = 0; end = len(ht) - 1
    assert ht[end][3] == ')', head
    i = end
    while True:
        if ht[i][3] == ')': d += 1
        elif ht[i][3] == '(':
            d -= 1
            if d == 0: break
        i -= 1
    for part in split_top(ht[i + 1:end]):
        if not part: continue
        j, _, _ = split_spec(part)
        if j < len(part):
            _, name, _ = declarator_name(part[j:])
            if name: names.add(name)
    bt = sig(body)
    i = 0; start = True; par = 0
    while i < len(bt):
        t = bt[i][3]
        if start and bt[i][0] == 'word' and t not in STMTKW:
            isdecl = t in STORAGE or t in TYPEKW or t in QUALS or t in TAGKW or t in typenames
            if not isdecl and i + 1 < len(bt):
                n = bt[i + 1]
                if n[0] == 'word' and n[3] not in STMTKW and not n[3][0].isdigit(): isdecl = True
            if isdecl:
                j = i; d = 0
                while not (bt[j][3] == ';' and d == 0):
                    if bt[j][3] in '([{': d += 1
                    elif bt[j][3] in ')]}': d -= 1
                    j += 1
                stmt = bt[i:j]
                k, storage, _ = split_spec(stmt)
                if 'extern' not in storage:
                    for part in split_top(stmt[k:]):
                        if not part: continue
                        _, name, _ = declarator_name(part)
                        if name: names.add(name)
                i = j
        t = bt[i][3]
        if t == '(': par += 1
        elif t == ')': par -= 1
        start = par == 0 and t in ('{', '}', ';')
        if par == 0 and t in ('else', 'do'): start = True
        if par == 0 and t == ':': start = True
        i += 1
    return names
