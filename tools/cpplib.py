#!/usr/bin/env python3
"""cpplib.py: the text and header-parsing helpers shared by the C -> C++ converters (tools/cpp_convert.py for
kh.mod, tools/cpp_convert_swv.py for swv21brew.mod): parenthesis matching, argument splitting, comment / string
segmentation, the struct and prototype parsers of the C headers, float literal formatting."""
import re, struct, collections

# ---------------------------------------------------------------- text helpers
def match_paren(s, i):
    """s[i] is '(' ; returns the index of its ')' (skips strings and comments)."""
    depth = 0; n = len(s)
    if i >= n or s[i] != '(': raise ValueError('unbalanced')
    while i < n:
        ch = s[i]
        if ch == '"' or ch == "'":
            q = ch; i += 1
            while s[i] != q:
                if s[i] == '\\': i += 1
                i += 1
        elif s.startswith('/*', i): i = s.index('*/', i) + 1
        elif ch == '(': depth += 1
        elif ch == ')':
            depth -= 1
            if depth == 0: return i
        i += 1
    raise ValueError('unbalanced')

def split_args(s):
    out = []; depth = 0; cur = ''; i = 0
    while i < len(s):
        ch = s[i]
        if ch == '"':
            j = i + 1
            while s[j] != '"':
                if s[j] == '\\': j += 1
                j += 1
            cur += s[i:j + 1]; i = j + 1; continue
        if ch in '([': depth += 1
        elif ch in ')]': depth -= 1
        if ch == ',' and depth == 0: out.append(cur); cur = ''
        else: cur += ch
        i += 1
    if cur.strip() or out: out.append(cur)
    return [a.strip() for a in out]

def segments(text):
    """[(is_code, text)] splitting comments and string literals out."""
    out = []; i = 0; n = len(text); start = 0
    while i < n:
        if text.startswith('/*', i):
            if i > start: out.append((True, text[start:i]))
            j = text.index('*/', i) + 2; out.append((False, text[i:j])); i = j; start = j
        elif text[i] == '"':
            if i > start: out.append((True, text[start:i]))
            j = i + 1
            while text[j] != '"':
                if text[j] == '\\': j += 1
                j += 1
            out.append((False, text[i:j + 1])); i = j + 1; start = i
        elif text[i] == "'":
            if i > start: out.append((True, text[start:i]))
            j = i + 1
            while text[j] != "'":
                if text[j] == '\\': j += 1
                j += 1
            out.append((False, text[i:j + 1])); i = j + 1; start = i
        else: i += 1
    if start < n: out.append((True, text[start:]))
    return out

def map_code(text, fn):
    return ''.join(fn(t) if c else t for c, t in segments(text))

def strip_parens(e):
    e = e.strip()
    while e.startswith('('):
        try:
            if match_paren(e, 0) != len(e) - 1: break
        except ValueError: break
        e = e[1:-1].strip()
    return e

CAST = re.compile(r'^\(\s*(?:const\s+)?(?:struct\s+)?[A-Za-z_]\w*(?:\s*\*+)?\s*\)\s*')
def strip_casts(e):
    e = strip_parens(e)
    while True:
        m = CAST.match(e)
        if not m: return e
        e = strip_parens(e[m.end():])

def camel(name):
    parts = name.split('_')
    return parts[0] + ''.join(p[:1].upper() + p[1:] for p in parts[1:])

def float_lit(bits):
    f = struct.unpack('<f', struct.pack('<I', bits & 0xffffffff))[0]
    if f != f: return 'FLOAT_NAN'
    if f in (float('inf'), float('-inf')): return 'FLOAT_INFINITY' if f > 0 else '-FLOAT_INFINITY'
    fmts = ('%.1f', '%.2f', '%.3f', '%.4f', '%.5f', '%.6f', '%.7f', '%.8f', '%.9g') if f == 0 or 1e-4 <= abs(f) < 1e9 else ('%.1e', '%.2e', '%.3e', '%.4e', '%.5e', '%.6e', '%.7e', '%.8e', '%.9g')
    for fmt in fmts:
        s = fmt % f
        try: back = struct.pack('<f', float(s))
        except OverflowError: continue   # rounded past the float range (3.4e+38 for FLT_MAX)
        if struct.unpack('<f', back)[0] == f and struct.unpack('<I', back)[0] == (bits & 0xffffffff):
            if 'e' in s or 'E' in s: return s + 'f'
            if '.' not in s: s += '.0'
            return s + 'f'
    return repr(f) + 'f'

def double_lit(lo, hi):
    d = struct.unpack('<d', struct.pack('<II', lo & 0xffffffff, hi & 0xffffffff))[0]
    for fmt in ('%.1f', '%.2f', '%.3f', '%.4f', '%.6f', '%.8f', '%.12g', '%.17g'):
        s = fmt % d
        if float(s) == d:
            if '.' not in s and 'e' not in s: s += '.0'
            return s
    return repr(d)


# ---------------------------------------------------------------- the C headers
class Field:
    def __init__(self, type_, name, dims, comment, fptr=None):
        self.type = re.sub(r'\s*\*', ' *', re.sub(r'\s+', ' ', type_)).strip()   # one space, 'T *' / 'T **'
        self.name = name; self.dims = dims; self.comment = comment; self.fptr = fptr
        m = re.search(r'/\*\s*\+0x([0-9a-fA-F]+)', comment or '')
        self.offset = int(m.group(1), 16) if m else None
        self.is_float = False
    def decl(self):
        if self.fptr: return self.fptr
        return '%s%s%s' % (self.type, ('' if self.type.endswith('*') else ' ') + self.name, ''.join('[%s]' % d for d in self.dims))

FIELD_RE = re.compile(r'\s*((?:const\s+)?(?:struct\s+)?[A-Za-z_]\w*(?:\s*\*+)?)\s*(?:(\(\*\s*(\w+)\s*\)\s*\([^)]*\))|([A-Za-z_]\w*)((?:\[[^\]]*\])*))\s*;\s*(/\*.*?\*/)?', re.S)
def parse_structs(h, structs, warn):
    """the `typedef struct X {...} X;` definitions of a header into structs: name -> {'fields', 'size', 'comment'}"""
    for m in re.finditer(r'typedef struct (\w+) \{(.*?)\n\}\s*\1;([^\n]*)', h, re.S):
        name, body, tail = m.group(1), m.group(2), m.group(3)
        fields = []; pos = 0
        while pos < len(body):
            fm = FIELD_RE.match(body, pos)
            if not fm:
                if body[pos:].strip() and not body[pos:].strip().startswith('/*'): warn('struct', name, 'unparsed:', body[pos:pos + 60].strip())
                mm = re.compile(r'\s*/\*.*?\*/', re.S).match(body, pos)
                if mm: pos = mm.end(); continue
                break
            type_, fptr, fpname, fname, dims, comment = fm.groups()
            if fptr: fields.append(Field(type_, fpname, [], comment, fptr=type_ + ' ' + fptr))
            else: fields.append(Field(type_.strip(), fname, re.findall(r'\[([^\]]*)\]', dims or ''), comment))
            pos = fm.end()
        sm = re.search(r'(0x[0-9a-fA-F]+|\d+) bytes', tail)
        structs[name] = {'fields': fields, 'size': int(sm.group(1), 0) if sm else None, 'comment': tail.strip()}

SIZES = {'int32': 4, 'uint32': 4, 'int16': 2, 'uint16': 2, 'int8': 1, 'uint8': 1, 'char': 1, 'boolean': 1, 'AECHAR': 2,
         'float': 4, 'double': 8, 'float64': 8, 'uint64': 8, 'int64': 8, 'int': 4, 'uint': 4, 'AEECLSID': 4, 'AEEEvent': 2,
         'AEERect': 8, 'AEEPoint': 4, 'AEETriangle': 12, 'AEECallback': 0x1c, 'AEEApplet': 0x20, 'AEEDeviceInfo': 0x40,
         'WebRequestListener': 4, 'PFNNOTIFY': 4, 'RGBVAL': 4, 'NativeColor': 4}
def sizeof(f, structs, warn):
    if f.fptr: return 4
    t = f.type
    if t.endswith('*'): n = 4
    elif t in SIZES: n = SIZES[t]
    elif t in structs and structs[t]['size']: n = structs[t]['size']
    else: warn('sizeof unknown', t); n = 4
    for d in f.dims: n *= int(d, 0)
    return n

def parse_params(p):
    """'T a, U *b' -> [(type, name)]"""
    p = p.strip()
    if p in ('', 'void'): return []
    out = []
    for a in split_args(p):
        a = re.sub(r'\s+', ' ', a.strip())
        m = re.match(r'(.*?)\(\s*\*\s*(\w+)\s*\)\s*(\(.*\))$', a)
        if m: out.append((m.group(1).strip() + ' (*)' + m.group(3), m.group(2))); continue
        m = re.match(r'(.*?)\s*\**\s*(\w+)((?:\[[^\]]*\])*)$', a)
        t = a[:len(a) - len(m.group(2)) - len(m.group(3))].strip()
        if m.group(3): t += m.group(3)
        out.append((t, m.group(2)))
    return out
