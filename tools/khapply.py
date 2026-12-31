# khapply.py: the C listing's editing helper (kh_mod.c is patched in place, never regenerated): rename functions
# everywhere, replace a function's text after its banner, set prototypes. Used from a Python prompt or a script.
# apply(RENAME={old: new}, NEW={addr: text after the banner up to the next banner}, HDR={name: prototype line})
import re, os
KH = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))   # the repository root
FILES = ['kh_mod.c', 'kh_mod.h', 'kh_types.h', 'README.md']
def rd(f): return open(os.path.join(KH, f), encoding='latin-1', newline='').read()
def wr(f, s): open(os.path.join(KH, f), 'w', encoding='latin-1', newline='').write(s)
def banner(addr, name):
    b = '/* ==== 0x%08X  (file offset 0x%05X)  %s ' % (addr, addr - 0x00100000, name)
    return b + '=' * (107 - 3 - len(b)) + ' */'
def apply(RENAME={}, NEW={}, HDR={}):
    for f in FILES:
        s = rd(f)
        for o, n in RENAME.items():
            s = re.sub(r'\b%s\b' % re.escape(o), n, s)
        if f == 'kh_mod.c':
            s = re.sub(r'^/\* ==== 0x([0-9A-F]{8})  \(file offset 0x[0-9A-F]{5}\)  (\S+) =+ \*/$',
                       lambda m: banner(int(m.group(1), 16), m.group(2)), s, flags=re.M)
            for a, t in NEW.items():
                m = re.search(r'^/\* ==== 0x%08X  .*$' % a, s, re.M); assert m, hex(a)
                e = s.find('\n/* ==== ', m.end()); e = len(s) if e < 0 else e
                s = s[:m.end()] + '\n' + t.strip('\n') + '\n' + s[e:]
        if f == 'kh_mod.h':
            for n, p in HDR.items():
                s, k = re.subn(r'^[^\n;]*\b%s\([^;]*\);[^\n]*$' % re.escape(n), lambda m: p, s, count=1, flags=re.M)
                assert k == 1, n
        wr(f, s)
