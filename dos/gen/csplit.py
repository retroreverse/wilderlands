"""Split a C shard into top-level items without changing a byte of any item.

Items: ('pp', text)    preprocessor line(s), including continuation lines
       ('decl', text)  declaration ending in ';' at brace depth 0
       ('func', text, name, head)  function definition; head is the text before the body '{'
       ('ws', text)    white space and comments between items
Concatenating the texts gives the file back.
"""
import re

def tokens(src):
    """Yield (kind, start, end): kind in ws, comment, pp, str, chr, punct, word."""
    i, n = 0, len(src); bol = True
    while i < n:
        c = src[i]
        if c in ' \t\r\n\f\v':
            j = i
            while j < n and src[j] in ' \t\r\n\f\v':
                if src[j] == '\n': bol = True
                j += 1
            yield 'ws', i, j; i = j; continue
        if src.startswith('/*', i):
            j = src.index('*/', i + 2) + 2; yield 'comment', i, j; i = j; continue
        if src.startswith('//', i):
            j = src.find('\n', i); j = n if j < 0 else j; yield 'comment', i, j; i = j; continue
        if c == '#' and bol:
            j = i
            while True:
                k = src.find('\n', j)
                if k < 0: j = n; break
                if src[k - 1] == '\\' or (src[k - 1] == '\r' and src[k - 2] == '\\'): j = k + 1; continue
                j = k; break
            yield 'pp', i, j; i = j; continue
        bol = False
        if c == '"' or c == "'":
            j = i + 1
            while src[j] != c:
                j += 2 if src[j] == '\\' else 1
            yield ('str' if c == '"' else 'chr'), i, j + 1; i = j + 1; continue
        if c.isalnum() or c == '_':
            j = i
            while j < n and (src[j].isalnum() or src[j] == '_'): j += 1
            yield 'word', i, j; i = j; continue
        yield 'punct', i, i + 1; i += 1

def split(src):
    items = []; toks = list(tokens(src)); i = 0
    while i < len(toks):
        k, a, b = toks[i]
        if k in ('ws', 'comment'):
            j = i
            while j < len(toks) and toks[j][0] in ('ws', 'comment'): j += 1
            items.append(('ws', src[a:toks[j - 1][2]])); i = j; continue
        if k == 'pp':
            items.append(('pp', src[a:b])); i += 1; continue
        # a declaration or a function definition
        depth = 0; par = 0; j = i; last_sig = None; isfunc = False; body_at = None
        while j < len(toks):
            kk, aa, bb = toks[j]; t = src[aa:bb]
            if kk == 'punct':
                if t == '(': par += 1
                elif t == ')': par -= 1
                elif t == '{':
                    if depth == 0 and par == 0 and last_sig == ')':
                        isfunc = True; body_at = aa
                    depth += 1
                elif t == '}':
                    depth -= 1
                    if depth == 0 and isfunc: j += 1; break
                elif t == ';' and depth == 0 and par == 0: j += 1; break
            if kk not in ('ws', 'comment', 'pp'): last_sig = t
            j += 1
        text = src[a:toks[j - 1][2]]
        if isfunc:
            head = src[a:body_at]
            # function name: the identifier before the first '(' at paren depth 0 that opens the parameter list
            m = None; d = 0
            for mm in re.finditer(r'[A-Za-z_]\w*|[()]', re.sub(r'/\*.*?\*/', ' ', head, flags=re.S)):
                pass
            h = re.sub(r'/\*.*?\*/', ' ', head, flags=re.S)
            # last top-level parenthesised group is the parameter list
            d = 0; end = len(h.rstrip()); pos = end - 1
            assert h.rstrip()[-1] == ')', head
            while True:
                ch = h[pos]
                if ch == ')': d += 1
                elif ch == '(':
                    d -= 1
                    if d == 0: break
                pos -= 1
            name = re.search(r'([A-Za-z_]\w*)\s*$', h[:pos]).group(1)
            items.append(('func', text, name, head))
        else:
            items.append(('decl', text))
        i = j
    assert ''.join(x[1] for x in items) == src
    return items

if __name__ == '__main__':
    import sys, collections
    for p in sys.argv[1:]:
        it = split(open(p, encoding='latin1').read())
        c = collections.Counter(x[0] for x in it)
        print(p, dict(c))
