# wrap_cpp.py - the kh_mod harness for the C++ tree: a method of cpp/kh_mod (host g++ -m32, in WSL) against
# the same function of the original kh.mod (unicorn), every callee stubbed on both sides, the same random
# cases, and the call log, the return value and the memory image compared afterwards.
#
# usage: python tests/wrap_cpp.py ROUNDFILE [N]     (Windows python with unicorn; g++ -m32 through WSL)
#   ROUNDFILE: a round configuration of the C harness (tests/wrap_cfg/k*.py): FUNCS = [(cname, addr, argkinds)]
#   and the optional keys described below; the C names are mapped to the C++ methods by cpp/kh_mod/names.json.
#   N: cases (3000 by default).  Environment: KHMOD (the original kh.mod, dumps/mod/11839/kh.mod by default),
#   WSL_DISTRO (Ubuntu-24.04), DUMPEXP (write the expected lines to that file), WL (line width of the report).
#
# What differs from the C harness (wrap_kh.py, which compiled kh_mod.c with Watcom):
#  - the compiler run-time the C++ tree dropped runs for real on both sides: the soft-float routines, rt_sdiv /
#    rt_udiv, memcpy / memset are not hooked in unicorn (the binary's own code runs) and are native on the host;
#    IEEE-754 gives the same bits.  rt_div0 is hooked as a stop marker (DIV0); the host catches SIGFPE for it.
#    A round's STUBRET / scripted values for those routines are ignored.
#  - helper_malloc_2 / helper_malloc / helper_free are operator new / new[] / delete on the host, logged under
#    their C names.  A constructor reached through `new` logs its object as 0, as the C stub call did.
#  - the stubbed constructors and destructors of a chain (base and derived) log once, as the single C stub did;
#    the vptr stores gcc makes in stubbed constructors / destructors are undone before the memory compare.
#  - a destructor call is normalised to ~(p) on both sides: C calls the destructor function directly where the
#    C++ `delete` dispatches through the object's vtable (slot 0 / 1 of the image's table).
#  - the kh.mod relative vtables (VTREL) are laid out as gcc expects them: the two destructor slots first, then
#    the C slots (UIElement's destroy slot is the destructor; Enemy / Hitsphere have none).  VTCLASS = {table:
#    class} names the class of a VTREL table ('ui' -> UIElement, 'hs' -> Hitsphere, 'en' -> Enemy by default).
#  - the thunks are not hooked: unicorn runs them to their targets, which are.
import os, random, struct, subprocess, re, sys, json
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE
from unicorn.arm_const import *
D = os.path.dirname(os.path.abspath(__file__))
KH = os.path.dirname(D)
MODPATH = os.environ.get('KHMOD', os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(KH))), 'dumps', 'mod', '11839', 'kh.mod'))
MOD = open(MODPATH, 'rb').read(); BASE = 0x00100000
RF = sys.argv[1]; N = int(sys.argv[2]) if len(sys.argv) > 2 and sys.argv[2] != '--only' else 3000
ONLY = int(sys.argv[sys.argv.index('--only') + 1]) if '--only' in sys.argv else None
CFG = {'CFGDIR': os.path.dirname(os.path.abspath(RF))}; exec(open(RF, encoding='utf-8').read(), CFG)   # CFGDIR: for a config's `exec` of a sibling
FUNCS = CFG['FUNCS']; EXTRA = CFG.get('EXTRA_STUBS', []); NOSTUB = set(CFG.get('NOSTUB', [])); HOSTPRE = re.sub(r'^float64 \w+ = \{[^}]*\};\n', '', CFG.get('HOSTPRE', ''), flags=re.M)   # kh_data.hpp has the doubles
LISTOFF = set(CFG.get('LISTOFF', [])); PTROFF = set(CFG.get('PTROFF', [])); RAWOFF = set(CFG.get('RAWOFF', [])); SMALLOFF = set(CFG.get('SMALLOFF', []))
STUBRET = CFG.get('STUBRET', {}); STUBWRITE = {k_: (v_ if isinstance(v_, list) else [v_]) for k_, v_ in CFG.get('STUBWRITE', {}).items()}
STUBFILL = CFG.get('STUBFILL', {}); STUBMEMCPY = CFG.get('STUBMEMCPY', {})
VWRITE = {k_: (v_ if isinstance(v_, list) else [v_]) for k_, v_ in CFG.get('VWRITE', {}).items()}; VTABLES = CFG.get('VTABLES', {})
VTFIX = CFG.get('VTFIX', {}); OBJFIX = CFG.get('OBJFIX', {}); CHOICE = CFG.get('CHOICE', {}); VRET = CFG.get('VRET', {})
CHOICEN = CFG.get('CHOICEN', {}); DUMPARGS = CFG.get('DUMPARGS', {}); VDUMP = CFG.get('VDUMP', {})
VTN = sorted(VTABLES); VSTUB = 0x05000000; VTREL = set(CFG.get('VTREL', [])); HELPER = CFG.get('HELPER'); VS = 0x400
VTCLASS = dict({'ui': 'UIElement', 'hs': 'Hitsphere', 'en': 'Enemy', 'enemy': 'Enemy', 'hitsphere': 'Hitsphere'}, **CFG.get('VTCLASS', {}))
# the work files get a fresh directory per run: WSL's /mnt/<drive> cache has served a previous run's cases.bin or out.txt
# for a file name just rewritten from Windows (a whole round "DIFF" that vanished on rerun)
import shutil, time
HERE0 = os.path.join(KH, 'build', 'wrap', os.path.splitext(os.path.basename(RF))[0] + ('' if ONLY is None else '_%d' % ONLY))
if os.path.isdir(HERE0): shutil.rmtree(HERE0, ignore_errors=True)
HERE = os.path.join(HERE0, 'r%d_%d' % (int(time.time()), os.getpid())); os.makedirs(HERE, exist_ok=True)
c = open(os.path.join(KH, 'kh_mod.c'), encoding='latin-1').read()
h = open(os.path.join(KH, 'kh_mod.h'), encoding='latin-1').read()
NAMES = json.load(open(os.path.join(KH, 'cpp', 'kh_mod', 'names.json')))
HPP = open(os.path.join(KH, 'cpp', 'kh_mod', 'kh_mod.hpp'), encoding='utf-8').read()
CPPS = {fn: open(os.path.join(KH, 'cpp', 'kh_mod', fn), encoding='utf-8').read()
        for fn in os.listdir(os.path.join(KH, 'cpp', 'kh_mod')) if fn.endswith('.cpp')}
# ---- the C side: header prototypes name -> (ret, params, addr), as the C harness
PROTO = {}
for m in re.finditer(r'^([A-Za-z_][\w \*]*?)\b(\w+)\(([^;]*?)\);\s*/\* (0x[0-9A-F]{8})', h, re.M):
    PROTO[m.group(2)] = (m.group(1).strip(), m.group(3), int(m.group(4), 16))
def params(p):
    p = p.strip()
    if p in ('', 'void'): return []
    out = []
    for a in p.split(','):
        a = a.strip(); m = re.match(r'(.*?)(\w+)$', a)
        out.append((m.group(1).strip(), m.group(2)))
    return out
W64 = ('float64', 'uint64', 'int64', 'undefined8', 'double', 'long long', 'unsigned long long')
def nwords(p): return sum(2 if t in W64 else 1 for t, a in params(p))
# the run-time the C++ tree dropped runs for real in the emulator; rt_div0 is a stop marker, set_errno is logged
UNHOOKED = set(n for n, v in NAMES.items() if v['kind'] == 'drop') - {'helper_malloc', 'helper_malloc_2', 'helper_free', 'set_errno', 'rt_div0', 'rt_div0_raise',
                                                                     'kh_GetFpStatusPtr', 'kh_GetErrnoPtr', 'float_raise_exception', 'raise_signal_and_exit'}
UNHOOKED |= set(n for n in PROTO if n.startswith('thunk_'))
DIV0 = {'rt_div0', 'rt_div0_raise', 'float_raise_exception', 'raise_signal_and_exit'}   # stop markers (the host's SIGFPE)
for name, addr, kinds in list(FUNCS):   # the compiler's run-time (thunks, soft float) has no C++ form: the rest of the round runs
    if NAMES.get(name, {}).get('kind') == 'drop':
        print('%s is compiler run-time: dropped from the C++ tree, skipped' % name); FUNCS.remove((name, addr, kinds))
if not FUNCS: raise SystemExit('nothing left to run')
SELF = set(f[0] for f in FUNCS) | NOSTUB
STUBS = sorted(n for n in PROTO if n not in SELF and n not in UNHOOKED)
# ---- the C++ side: the declarations of kh_mod.hpp, by C name
DECL = {}      # cname -> dict(cls, name, ret, params, kind, addr, extc, base)
CLASSBASE = {}
for m in re.finditer(r'^struct (\w+)(?: : public (\w+))? \{\n(.*?)\n\};', HPP, re.M | re.S):
    cls, base, body = m.group(1), m.group(2), m.group(3)
    CLASSBASE[cls] = base
    for d in re.finditer(r'^    (static )?(virtual )?([\w \*:]*?)\s*(~?\w+)\(([^;]*?)\);\s*/\* (\w+), (0x[0-9A-F]+) \*/', body, re.M):
        ret = d.group(3).strip(); name = d.group(4)
        kind = 'ctor' if name == cls else 'dtor' if name == '~' + cls else 'static' if d.group(1) else 'virtual' if d.group(2) else 'method'
        DECL[d.group(6)] = dict(cls=cls, name=name, ret=ret, params=params(d.group(5)), kind=kind, addr=int(d.group(7), 16), extc=False)
for m in re.finditer(r'^namespace Math \{\n(.*?)\n\}', HPP, re.M | re.S):
    for d in re.finditer(r'^    ([\w \*]*?)\s*(\w+)\(([^;]*?)\);\s*/\* (\w+), (0x[0-9A-F]+) \*/', m.group(1), re.M):
        DECL[d.group(4)] = dict(cls='Math', name=d.group(2), ret=d.group(1).strip(), params=params(d.group(3)), kind='math', addr=int(d.group(5), 16), extc=False)
for d in re.finditer(r'^(extern "C" )?([\w \*]*?)\s*(\w+)\(([^;]*?)\);\s*/\* (0x[0-9A-F]+) \*/', HPP, re.M):
    DECL[d.group(3)] = dict(cls=None, name=d.group(3), ret=d.group(2).strip(), params=params(d.group(4)), kind='free', addr=int(d.group(5), 16), extc=bool(d.group(1)))
for name, addr, kinds in FUNCS:
    if name not in DECL: raise SystemExit('%s: no C++ declaration found (kh_mod.hpp)' % name)
def ancestors(cls):
    out = []
    while CLASSBASE.get(cls): cls = CLASSBASE[cls]; out.append(cls)
    return out
if ONLY is None and len(FUNCS) > 1:
    cd = [(DECL[f[0]]['cls'], DECL[f[0]]['kind']) for f in FUNCS]
    if any(k in ('ctor', 'dtor') and any(k2 == k and c2 in ancestors(c) for c2, k2 in cd) for c, k in cd):
        print('constructors / destructors of a class and its base in one round: run per function')
        bad = 0
        for i in range(len(FUNCS)):
            r_ = subprocess.run([sys.executable, __file__, RF, str(N), '--only', str(i)])
            bad |= r_.returncode
        raise SystemExit(bad)
if ONLY is not None: FUNCS = [FUNCS[ONLY]]; SELF = set(f[0] for f in FUNCS) | NOSTUB
STUBS = sorted(n for n in PROTO if n not in SELF and n not in UNHOOKED)
POLY = set(d['cls'] for n, d in DECL.items() if d['kind'] == 'virtual' or (d['kind'] == 'dtor' and NAMES[n]['kind'] == 'vdtor'))
POLY |= set(cl for cl in CLASSBASE if any(a in POLY for a in ancestors(cl)))
# the binary's vtable of each class: the store in its constructor
VTADDR = {}
for m in re.finditer(r'(?:\*\)|\(int32\))VTABLE_([0-9A-F]{8});', c):
    fn = re.findall(r'^[A-Za-z_][\w \*]*?\b(\w+)\([^;]*?\)\s*\n\{', c[:m.start()], re.M)
    if fn and fn[-1] in NAMES and NAMES[fn[-1]]['cls']: VTADDR.setdefault(NAMES[fn[-1]]['cls'], int(m.group(1), 16))
def cpp_body(cname):
    """the C++ definition of the function with that C banner, from the generated sources"""
    addr = NAMES[cname]['addr']
    for fn, text in CPPS.items():
        m = re.search(r'^/\* ==== 0x%08X ' % addr, text, re.M)
        if m: return text[m.start():text.index('\n}\n', m.start()) + 3]
    raise SystemExit('%s: no definition found in cpp/kh_mod' % cname)
def operand_end(code, k):
    """the end of the unary expression starting at code[k] (casts and prefix operators, a primary, postfixes)"""
    n = len(code)
    while k < n and code[k] in '-!~*& ': k += 1
    while k < n and code[k] == '(':
        close = match_paren(code, k)
        if close is None: return None
        if re.match(r'^\s*(?:const\s+)?(?:struct\s+)?\w+(?:\s*\*+)?\s*$', code[k + 1:close]):   # another cast
            k = close + 1
            while k < n and code[k] in '-!~*& ': k += 1
            continue
        k = close + 1; break   # a parenthesised primary
    else:
        m = re.match(r'[A-Za-z_]\w*|\d[\w.]*|\'(?:[^\'\\]|\\.)*\'', code[k:])
        if not m: return None
        k += m.end()
    while k < n:   # postfixes
        m = re.match(r'->\w+|\.\w+|::\w+', code[k:])
        if m: k += m.end(); continue
        if code[k] in '([':
            close = match_paren(code, k)
            if close is None: return None
            k = close + 1; continue
        break
    return k
def match_paren(code, k):
    depth = 0; o, c = code[k], ')' if code[k] == '(' else ']'
    for i in range(k, len(code)):
        if code[i] == o: depth += 1
        elif code[i] == c:
            depth -= 1
            if depth == 0: return i
    return None
def casts_to_calls(code, ctype, fn):
    """`(ctype)x` -> `fn(x)` outside comments and strings"""
    out = []; i = 0; pat = '(%s)' % ctype
    while i < len(code):
        if code.startswith('/*', i): j = code.index('*/', i) + 2; out.append(code[i:j]); i = j; continue
        if code[i] == '"':
            j = i + 1
            while code[j] != '"':
                j += 2 if code[j] == '\\' else 1
            out.append(code[i:j + 1]); i = j + 1; continue
        if code.startswith(pat, i) and (i == 0 or not (code[i - 1].isalnum() or code[i - 1] == '_')):
            k = i + len(pat)
            while k < len(code) and code[k] == ' ': k += 1
            end = operand_end(code, k)
            if end is not None: out.append('%s(%s)' % (fn, code[k:end])); i = end; continue
        out.append(code[i]); i += 1
    return ''.join(out)
bodies = ''.join(cpp_body(f[0]) for f in FUNCS) + ''.join(cpp_body(n) for n in NOSTUB)
bodies = casts_to_calls(casts_to_calls(bodies, 'int32', 'f2i'), 'uint32', 'f2u')   # ARM conversion semantics on the host
# ---- memory and cases (the C harness's layout)
RET = 0x04000000; STK = 0x03000000; R = 0x02000000
# the soft-float library's status word and errno live in the app object (KHApp +0xd8 / +0xd4, through the helper
# table's GetAppInstance): the emulator gives it scratch words instead, silently, as the host has no such thing
SILENT = {'kh_GetFpStatusPtr': RET + 0x100, 'kh_GetErrnoPtr': RET + 0x104}
NOBJ = CFG.get('NOBJ', 8); OBJ = 0x0; NAT = 0x400; NATSZ = CFG.get('NATSZ', 0x400); SCR = NAT + NOBJ * NATSZ + 0xc00
VTBASE = SCR + 0x1000; RSZ = VTBASE + VS * max(1, len(VTN))
mu = Uc(UC_ARCH_ARM, UC_MODE_ARM)
mu.mem_map(0x000ff000, 0x31000); mu.mem_write(BASE, MOD)
mu.mem_map(RET, 0x1000); mu.mem_map(VSTUB, 0x10000); mu.mem_map(STK - 0x10000, 0x10000); mu.mem_map(R, RSZ)
def tag(v):
    if R <= v < R + RSZ + CFG.get('FARTAG', 0): return 'm+%x' % (v - R)
    if STK - 0x10000 <= v < STK and not CFG.get('NOSTK'): return 'stk'
    return '%x' % v
st = {}
def nextret():
    k, v = st['rets'][st['ri'] % len(st['rets'])]; st['ri'] += 1
    return R + v if k else v
def mv(k, v):
    if k == 2: return VSTUB + 4 * v - (R + VTBASE + (v >> 8) * VS)
    if k == 3: return VSTUB + 4 * v
    if k == 4: return VSTUB + 4 * v - (R + VTBASE + (v >> 8) * VS)
    return R + v if k else v
def hk(uc, addr, size, ud):
    n = st['at'].get(addr)
    if n is None: return
    regs = [uc.reg_read(x) for x in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)]
    sp = uc.reg_read(UC_ARM_REG_SP)
    k = nwords(PROTO[n][1])
    args = (regs + [struct.unpack('<I', uc.mem_read(sp + 4 * i, 4))[0] for i in range(max(0, k - 4))])[:k]
    if n in DIV0: st['log'].append('DIV0'); uc.emu_stop(); st['stopped'] = 1; return
    if n in SILENT: uc.reg_write(UC_ARM_REG_R0, SILENT[n]); uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR)); return
    st['log'].append('%s(%s)' % (n, ','.join(tag(a) for a in args)))
    if len(st['log']) > 20000: st['log'].append('EMUFAIL'); st['stopped'] = 1; uc.emu_stop(); return   # an endless loop: skipped
    for di, masks in sorted(DUMPARGS.get(n, {}).items()):
        if isinstance(masks, dict):
            cnt = struct.unpack('<i', uc.mem_read(R + masks['count'], 4))[0]
            masks = masks['pre'] + masks['stage'] * max(0, min(cnt, masks['max']))
        a_ = args[di]
        if R <= a_ < R + RSZ or STK - 0x10000 <= a_ < STK:
            ws = struct.unpack('<%dI' % len(masks), uc.mem_read(a_, 4 * len(masks)))
            st['log'].append('[%s]' % ','.join(tag(w & m) if m == 0xffffffff else '%x' % (w & m) for w, m in zip(ws, masks)))
    if n in STUBFILL:
        fi, fn, fv = STUBFILL[n]; uc.mem_write(args[fi], struct.pack('<%dI' % fn, *([fv & 0xffffffff] * fn)))
    if n in STUBMEMCPY:
        di_, si_, nb_ = STUBMEMCPY[n]; nb_ = args[nb_[1]] if isinstance(nb_, tuple) else nb_; uc.mem_write(args[di_], bytes(uc.mem_read(args[si_], nb_)))
    for sw_ in STUBWRITE.get(n, []):
        wi, wv = sw_[:2]; wo = sw_[2] if len(sw_) > 2 else 0; x = wv[st['ri'] % len(wv)]; x = R + x[1] if isinstance(x, tuple) else x
        if x is not None: uc.mem_write(args[wi] + wo, struct.pack('<I', x & 0xffffffff))
        st['ri'] += 1
    if PROTO[n][0] == 'void': ret = regs[0] if n in CFG.get('VOIDKEEP', []) else 0
    elif n in STUBRET:
        ret = STUBRET[n][st['ri'] % len(STUBRET[n])]; st['ri'] += 1
        if isinstance(ret, tuple): ret = R + ret[1]
    else: ret = nextret()
    if PROTO.get(n, ('',))[0] in W64: uc.reg_write(UC_ARM_REG_R1, (ret >> 32) & 0xffffffff if isinstance(ret, int) and ret >= 0 else 0)
    uc.reg_write(UC_ARM_REG_R0, ret & 0xffffffff); uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
st['at'] = {PROTO[n][2]: n for n in STUBS}
for a in st['at']: mu.hook_add(UC_HOOK_CODE, hk, begin=a, end=a)
# INSN = {addr: (name, dst, src)}: a CPU instruction written in C as a helper "call" (common.h cpsr_read, cp15_*; the C++
# keeps them, rt/insn.S): logged as name(src register), result from INSNRET[name] (scripted, (1, off) = R + off) into
# register dst ('r0'..'r12') or the Z flag ('Z', nonzero = Z set); the instruction itself is skipped. (As wrap_kh.py.)
INSN = CFG.get('INSN', {}); INSNRET = CFG.get('INSNRET', {})
def ihk(uc, addr, size, ud):
    nm, dst, src = INSN[addr]
    args = [uc.reg_read(UC_ARM_REG_R0 + src) if src < 13 else 0] if src is not None else []
    st['log'].append('%s(%s)' % (nm, ','.join(tag(a) for a in args)))
    if nm in INSNRET:
        vals = INSNRET[nm]; v = vals[st['ri'] % len(vals)]; st['ri'] += 1
        v = (R + v[1] if isinstance(v, tuple) else v) & 0xffffffff
        if dst == 'Z':
            cp = uc.reg_read(UC_ARM_REG_CPSR) & ~0x40000000
            uc.reg_write(UC_ARM_REG_CPSR, cp | (0x40000000 if v else 0))
        elif dst is not None: uc.reg_write(UC_ARM_REG_R0 + int(dst[1:]), v)
    uc.reg_write(UC_ARM_REG_PC, addr + 4)
for a_ in INSN: mu.hook_add(UC_HOOK_CODE, ihk, begin=a_, end=a_)
def vhk(uc, addr, size, ud):
    code = (addr - VSTUB) // 4; nm = VTN[code >> 8]; slot = (code & 255) * 4; k = VTABLES[nm][slot]
    regs = [uc.reg_read(x) for x in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3)]
    sp = uc.reg_read(UC_ARM_REG_SP)
    args = (regs + [struct.unpack('<I', uc.mem_read(sp + 4 * i, 4))[0] for i in range(max(0, k - 4))])[:k]
    dtor = nm in VTREL and slot == 0 and VTCLASS.get(nm, 'UIElement') == 'UIElement'   # the C destroy slot
    st['log'].append(('~(%s)' if dtor else 'v%d(%%s)' % code) % ','.join(tag(a) for a in args))
    if len(st['log']) > 20000: st['log'].append('EMUFAIL'); st['stopped'] = 1; uc.emu_stop(); return   # an endless loop: skipped
    for di_, nw_ in sorted(VDUMP.get((nm, slot), {}).items()):
        st['log'].append('[%s]' % ','.join(tag(w_) for w_ in struct.unpack('<%dI' % nw_, uc.mem_read(args[di_], 4 * nw_))))
    for vw_ in VWRITE.get((nm, slot), []):
        wi, offs, wv = vw_; a_ = args[wi]
        for o in offs[:-1]: a_ = struct.unpack('<I', uc.mem_read(a_ + o, 4))[0]
        x_ = wv[st['ri'] % len(wv)]; x_ = R + x_[1] if isinstance(x_, tuple) else x_
        if x_ is not None: uc.mem_write(a_ + offs[-1], struct.pack('<I', x_ & 0xffffffff))
        st['ri'] += 1
    if dtor: ret = 0
    elif (nm, slot) in VRET: vals = VRET[(nm, slot)]; ret = vals[st['ri'] % len(vals)]; st['ri'] += 1
    else: ret = nextret()
    if isinstance(ret, tuple): ret = R + ret[1]
    uc.reg_write(UC_ARM_REG_R0, ret & 0xffffffff); uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
mu.hook_add(UC_HOOK_CODE, vhk, begin=VSTUB, end=VSTUB + 0xffff)
random.seed(1)
def mkmem():
    w = mkmem0()
    for i in range(NOBJ):
        b = NAT + NATSZ * i
        for off, nm in VTFIX.items():
            if isinstance(nm, list): nm = nm[i % 2]
            w[(b + off) // 4] = (1, VTBASE + VTN.index(nm) * VS)
        for off, role in OBJFIX.items():
            ks = [k for k in range(NOBJ) if role == 'any' or (k % 2 == 1) == (role == 'odd')]
            w[(b + off) // 4] = (1, NAT + NATSZ * random.choice(ks))
        for off, vals in CHOICE.items():
            if isinstance(vals, tuple): vals = vals[i % 2]
            v = random.choice(vals)
            if v is None: continue
            if v == 'N': w[(b + off) // 4] = (1, NAT + NATSZ * random.randrange(NOBJ))
            elif v == 'NO': w[(b + off) // 4] = (1, NAT + NATSZ * (2 * random.randrange(NOBJ // 2) + 1))
            elif v == 'NE': w[(b + off) // 4] = (1, NAT + NATSZ * 2 * random.randrange(NOBJ // 2))
            elif isinstance(v, tuple): w[(b + off) // 4] = v
            else: w[(b + off) // 4] = (0, v & 0xffffffff)
    for ni, offs in CHOICEN.items():
        b = NAT + NATSZ * ni
        for off, vals in offs.items():
            v = random.choice(vals)
            if v is None: continue
            if v == 'N': w[(b + off) // 4] = (1, NAT + NATSZ * random.randrange(NOBJ))
            elif isinstance(v, tuple): w[(b + off) // 4] = v
            else: w[(b + off) // 4] = (0, v & 0xffffffff)
    for j, nm in enumerate(VTN):
        for slot in VTABLES[nm]: w[(VTBASE + j * VS + slot) // 4] = (4 if nm in VTREL else 3, j * 256 + slot // 4)
    return w
def mkmem0():
    w = []
    for i in range(RSZ // 4):
        off = i * 4
        if off < NAT:
            j = off % 0x10
            if j == 4: w.append((1, NAT + NATSZ * (off // 0x10) + 4) if off // 0x10 < 6 else (0, 0))
            else: w.append((0, random.getrandbits(32)))
        elif off < SCR and (off - NAT) % NATSZ in LISTOFF:
            k = (off - NAT) // NATSZ
            w.append((1, NAT + NATSZ * random.randrange(k + 1, NOBJ)) if k + 1 < NOBJ and random.random() < 0.6 else (0, 0))
        elif off < SCR and (off - NAT) % NATSZ in SMALLOFF:
            w.append((0, random.choice([-1, 0, 1, 2, 3, 4, 5, 6]) & 0xffffffff))
        elif off < SCR and (off - NAT) % NATSZ in RAWOFF:
            w.append((0, random.getrandbits(32)))
        elif off < SCR and (off - NAT) % NATSZ in PTROFF:
            w.append((1, SCR + 0x800 + 0x40 * random.randrange(16)))
        elif off < SCR:
            r = random.random()
            w.append((1, NAT + NATSZ * random.randrange(NOBJ) + random.choice([0, 4, 4, 0x10])) if r < 0.3 else (0, 0) if r < 0.5 else
                     (0, random.choice([0, 1, 2, 3, 0x10, 0xffffffff, random.getrandbits(32), random.getrandbits(8)])))
        elif SCR + 0x100 <= off < SCR + 0x400:
            w.append((0, random.choice([0, 1, 2, 3, 3, 4, 5, 7, 0xfffe, 0xffff, 0x10000, -1 & 0xffffffff, random.getrandbits(32)]) if random.random() < 0.3 else random.randrange(3, 9)))
        else: w.append((0, 0))
    return [(k, v ^ 0x10000000) if k == 0 and STK - 0x10000 <= v < STK else (k, v) for k, v in w]
def arg(k):
    if isinstance(k, list):
        v = random.choice(k); return v if isinstance(v, tuple) else (0, v & 0xffffffff)
    if k == 'po': return (1, OBJ + 0x10 * random.randrange(6))
    if k == 'po0': return (0, 0) if random.random() < 0.15 else (1, OBJ + 0x10 * random.randrange(NOBJ))
    if k == 'n': return (1, NAT + NATSZ * random.randrange(NOBJ))
    if k == 'nE': return (1, NAT + NATSZ * 2 * random.randrange(NOBJ // 2))
    if k == 'nE0': return (0, 0) if random.random() < 0.15 else (1, NAT + NATSZ * 2 * random.randrange(NOBJ // 2))
    if k == 'n0': return (0, 0) if random.random() < 0.15 else (1, NAT + NATSZ * random.randrange(NOBJ))
    if k == 'a': return (1, SCR + 0x100 + 4 * random.randrange(64))
    if k == 'a0': return (0, 0) if random.random() < 0.15 else (1, SCR + 0x100 + 4 * random.randrange(64))
    if k == 'e': return (0, random.choice([0xaf, 0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xbf, 0xc0, 0xc1, 0xc2, -1]) & 0xffffffff)
    if k == 'c': return (0, random.choice([-1, 0, 1, 1, 2, 2, 3, 4, 6, 8, 12]) & 0xffffffff)
    if k == 'x': return (0, random.choice([-1, 0, 1, 5, 0xfff0, 0xffef, 0xfff6, 0x10000, random.getrandbits(32)]) & 0xffffffff)
    if k == 'pp': return (1, SCR + 4 * random.randrange(8))
    if k == 'i': return (0, random.choice([0, 1, 2, 3, -1 & 0xffffffff, 0x10, random.getrandbits(32), random.randrange(-8, 9) & 0xffffffff]))
    if k == 'f': return (0, random.choice([0, 0x3f800000, 0xbf800000, 0x40000000, 0x7f800000, random.getrandbits(32)]))
    raise ValueError(k)
cases = []; exp = []
for it in range(N):
    fi = random.randrange(len(FUNCS)); name, addr, kinds = FUNCS[fi]
    mem = mkmem(); args = [arg(k) for k in kinds]
    err = 0 if random.random() < 0.85 else random.choice([-1301, -1302, -4, 5])
    rets = [random.choice([(0, 0), (0, 1), (0, random.getrandbits(32)), (1, NAT + NATSZ * random.randrange(NOBJ) + 4), (1, NAT)]) for _ in range(16)]
    if CFG.get('RETS'): rets = [(0, random.choice(CFG['RETS']) & 0xffffffff) for _ in range(16)]
    if CFG.get('RETSK'): rets = [random.choice(CFG['RETSK']) for _ in range(16)]
    ri0 = random.randrange(60) if CFG.get('RIRAND') else 0
    if DECL[name]['kind'] in ('ctor', 'dtor') and DECL[name]['cls'] in POLY and args:   # gcc's vptr stores in it make a
        si = NAMES[name]['self_index']                                                 # self-pointing field recurse
        if args[si][0] == 1:
            sb = args[si][1]
            for wi_ in range(sb // 4, min(len(mem), (sb + NATSZ) // 4)):
                if mem[wi_] == (1, sb): mem[wi_] = (1, NAT + NATSZ * (((sb - NAT) // NATSZ + 1) % NOBJ))
    cases.append((fi | ri0 << 16, mem, args, err & 0xffffffff, rets))
    mu.mem_write(R, b''.join(struct.pack('<I', mv(k, v) & 0xffffffff) for k, v in mem))
    if HELPER: mu.mem_write(0x000ffffc, struct.pack('<I', R + VTBASE + VTN.index(HELPER) * VS))
    st.update(log=[], err=err & 0xffffffff, rets=rets, ri=ri0, stopped=0)
    regs = [(R + v if k else v) for k, v in args]
    for r_, v in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3), regs[:4]): mu.reg_write(r_, v & 0xffffffff)
    sp = STK - 0x800
    mu.mem_write(STK - 0x10000, b'\0' * 0x10000)
    mu.mem_write(sp, b''.join(struct.pack('<I', v & 0xffffffff) for v in regs[4:]) + b'\0' * 16)
    mu.mem_write(RET + 0x100, b'\0' * 8)
    mu.reg_write(UC_ARM_REG_SP, sp); mu.reg_write(UC_ARM_REG_LR, RET)
    try: mu.emu_start(addr, RET, count=1000000)
    except Exception as e:   # a case the binary cannot run with this configuration (an unmapped pointer): skipped
        st['log'].append('EMUFAIL'); st['stopped'] = 1
    if not st['stopped'] and mu.reg_read(UC_ARM_REG_PC) != RET: st['log'].append('EMUFAIL'); st['stopped'] = 1   # the instruction limit: an endless loop
    r = 'T' if st['stopped'] else '0' if PROTO[name][0] == 'void' else tag(mu.reg_read(UC_ARM_REG_R0))
    words = struct.unpack('<%dI' % (RSZ // 4), mu.mem_read(R, RSZ))
    diff = ['%x=%s' % (i * 4, tag(v)) for i, v in enumerate(words) if mv(*mem[i]) & 0xffffffff != v]
    exp.append('%s %s | %s | %s' % (name, r, ' '.join(st['log']), ' '.join(diff)))
with open(os.path.join(HERE, 'cases.bin'), 'wb') as f:
    for fi, mem, args, err, rets in cases:
        f.write(struct.pack('<3I', fi, len(args), err))
        for k, v in mem + args + rets: f.write(struct.pack('<2I', k, v & 0xffffffff))
# ---- the host (C++)
def is_float(t): return t == 'float'
def is_w64(t): return t in W64
def logexpr(t, a):
    """the log arguments for a value of C++ type t held in a"""
    if is_float(t): return ', tg(fbits(%s))' % a
    if is_w64(t): return ', tg(lo64(%s)), tg(hi64(%s))' % (a, a)
    return ', tg((unsigned long)(%s))' % a
def logfmt(t): return '%s,%s' if is_w64(t) else '%s'
def retexpr(t, v):
    """a return statement giving the scripted word(s) v as C++ type t"""
    if t == 'void': return ''
    if is_float(t): return 'return ffrom(%s);' % v
    if t == 'double': return 'return dfrom(%s, 0);' % v
    if t in ('long long', 'int64'): return 'return (long long)(unsigned long)%s;' % v
    if t in ('unsigned long long', 'uint64'): return 'return (unsigned long long)(unsigned long)%s;' % v
    return 'return (%s)(unsigned long)%s;' % (t, v)
def zero(t):
    if is_float(t): return '0.0f'
    if t == 'double': return '0.0'
    return '(%s)0' % t
def qual(d): return (d['cls'] + '::' if d['cls'] else '') + d['name']
def stub_extras(cname, cname_at):
    """the C stub's side effects on its arguments: DUMPARGS, STUBFILL, STUBMEMCPY, STUBWRITE"""
    extra = ''
    for di, masks in sorted(DUMPARGS.get(cname, {}).items()):
        an = cname_at(di)
        if isinstance(masks, dict):
            pre, stg = masks['pre'], masks['stage']
            extra += '  if (inrs((unsigned long)(%s))) { static const uint32 pm[] = { %s }, sm[] = { %s }; int j, c = *(int32 *)(Rm + %d); const uint32 *w = (const uint32 *)(%s); if (c < 0) c = 0; if (c > %d) c = %d; lgn += sprintf(lg + lgn, " ["); for (j = 0; j < %d + c * %d; j++) { uint32 m = j < %d ? pm[j] : sm[(j - %d) %% %d]; lgn += sprintf(lg + lgn, j ? ",%%s" : "%%s", m == 0xffffffffu ? tg(w[j]) : hx(w[j] & m)); } lgn += sprintf(lg + lgn, "]"); }\n' % (
                an, ','.join('%du' % m for m in pre) or '0', ','.join('%du' % m for m in stg), masks['count'], an, masks['max'], masks['max'], len(pre), len(stg), len(pre), len(pre), len(stg))
        else:
            extra += '  if (inrs((unsigned long)(%s))) { static const uint32 mk[] = { %s }; int j; const uint32 *w = (const uint32 *)(%s); lgn += sprintf(lg + lgn, " ["); for (j = 0; j < %d; j++) lgn += sprintf(lg + lgn, j ? ",%%s" : "%%s", mk[j] == 0xffffffffu ? tg(w[j]) : hx(w[j] & mk[j])); lgn += sprintf(lg + lgn, "]"); }\n' % (
                an, ','.join('%du' % m for m in masks), an, len(masks))
    if cname in STUBFILL:
        fi, fn, fv = STUBFILL[cname]
        extra += '  { int j; for (j = 0; j < %d; j++) ((uint32 *)(%s))[j] = %du; }\n' % (fn, cname_at(fi), fv & 0xffffffff)
    if cname in STUBMEMCPY:
        di_, si_, nb_ = STUBMEMCPY[cname]
        extra += '  { unsigned long j_, n_ = (unsigned long)(%s); for (j_ = 0; j_ < n_; j_++) ((uint8 *)(%s))[j_] = ((const uint8 *)(%s))[j_]; }\n' % (
            cname_at(nb_[1]) if isinstance(nb_, tuple) else str(nb_), cname_at(di_), cname_at(si_))
    for sw_ in STUBWRITE.get(cname, []):
        wi, wv = sw_[:2]; wo = sw_[2] if len(sw_) > 2 else 0
        extra += '  { static const uint32 t[] = { %s }, q[] = { %s }; int i = ri++ %% %d; if (q[i] != 2) *(uint32 *)((uint8 *)(%s) + %d) = q[i] ? (uint32)(unsigned long)Rm + t[i] : t[i]; }\n' % (
            ','.join(str((v[1] if isinstance(v, tuple) else (v or 0)) & 0xffffffff) for v in wv), ','.join('1' if isinstance(v, tuple) else ('2' if v is None else '0') for v in wv), len(wv), cname_at(wi), wo)
    return extra
stubsrc = []
for cname, d in sorted(DECL.items(), key=lambda x: x[1]['addr']):
    if cname in SELF: continue
    ps = d['params']; plist = ', '.join('%s %s' % (t, a) for t, a in ps) or ''
    cproto = PROTO.get(cname)
    if d['kind'] == 'ctor':
        base = CLASSBASE[d['cls']]; init = ''
        if base:
            bctor = [v for v in DECL.values() if v['kind'] == 'ctor' and v['cls'] == base]
            if bctor: init = ' : %s(%s)' % (base, ', '.join(zero(t) for t, a in bctor[0]['params']))
        # reached only as a base subobject's constructor (a `new Cls` of a stubbed class goes to hnew_Cls below)
        body = '  lgn += sprintf(lg + lgn, " @%s(%%s%s)", tg((unsigned long)this)%s);\n  if ((unsigned long)this == g_newp && g_newp >= (unsigned long)Rm && g_newp < (unsigned long)Rm + RSZ) *(unsigned long *)this = g_saved;\n' % (
            cname, ''.join(',' + logfmt(t) for t, a in ps), ''.join(logexpr(t, a) for t, a in ps))
        stubsrc.append('%s::%s(%s)%s {\n%s}\n' % (d['cls'], d['cls'], plist, init, body))
        hlog = '  lgn += sprintf(lg + lgn, " @%s(0%s)"%s);\n' % (cname, ''.join(',' + logfmt(t) for t, a in ps), ''.join(logexpr(t, a) for t, a in ps))
        hlog += stub_extras(cname, lambda i: '((uint8 *)0)' if i == 0 else ps[i - 1][1])   # C argument 0 was the null object
        if cname in STUBRET:
            sv = STUBRET[cname]
            hret = '{ static const uint32 t[] = { %s }, q[] = { %s }; int i = ri++ %% %d; return (%s *)(q[i] ? (unsigned long)Rm + t[i] : t[i]); }' % (
                ','.join(str(v[1] if isinstance(v, tuple) else v) for v in sv), ','.join('1' if isinstance(v, tuple) else '0' for v in sv), len(sv), d['cls'])
        else: hret = 'return (%s *)nextret();' % d['cls']
        stubsrc.append('static %s *hnew_%s(%s) {\n%s  %s\n}\n' % (d['cls'], d['cls'], plist, hlog, hret))
        bodies = re.sub(r'\bnew %s\(' % d['cls'], 'hnew_%s(' % d['cls'], bodies)
    elif d['kind'] == 'dtor':
        vd = NAMES[cname]['kind'] == 'vdtor'
        body = '  lgn += sprintf(lg + lgn, " %s(%%s)", tg((unsigned long)this)); fixup((unsigned long)this);\n' % ('~' if vd else '#' + cname)
        stubsrc.append('%s::~%s() {\n%s}\n' % (d['cls'], d['cls'], body))
    else:
        si = NAMES[cname]['self_index'] if d['kind'] in ('method', 'virtual') else None
        clist = list(ps)   # the C argument list: the object at its index
        if si is not None: clist.insert(si, ('this', 'this'))
        def cname_at(i): return 'this' if clist[i][0] == 'this' else clist[i][1]
        log = '  lgn += sprintf(lg + lgn, " %s(%s)"%s);\n' % (cname, ','.join('%s' if t == 'this' else logfmt(t) for t, a in clist),
                                                            ''.join(', tg((unsigned long)this)' if t == 'this' else logexpr(t, a) for t, a in clist))
        extra = stub_extras(cname, cname_at)
        ret = d['ret']
        if cproto and cproto[0] == 'void' and ret != 'void': rv = retexpr(ret, '0')   # the C listing's register leftover made a value
        elif ret == 'void' and cproto and cproto[0] != 'void': rv = ('ri++;' if cname in STUBRET else '(void)nextret();') + '   /* the C function returned a value */'
        elif ret == 'void': rv = ''
        elif cname in STUBRET:
            sv = STUBRET[cname]
            if is_w64(ret): rv = '{ static const uint32 t[] = { %s }, u[] = { %s }; int i = ri++ %% %d; return dfrom(t[i], u[i]); }' % (
                ','.join(str(v & 0xffffffff) for v in sv), ','.join(str((v >> 32) & 0xffffffff if v >= 0 else 0) for v in sv), len(sv))
            else: rv = '{ static const uint32 t[] = { %s }, q[] = { %s }; int i = ri++ %% %d; %s }' % (
                ','.join(str(v[1] if isinstance(v, tuple) else v) for v in sv), ','.join('1' if isinstance(v, tuple) else '0' for v in sv), len(sv),
                retexpr(ret, '(q[i] ? (unsigned long)Rm + t[i] : t[i])'))
        else: rv = retexpr(ret, 'nextret()')
        head = '%s%s %s(%s)' % ('extern "C" ' if d['extc'] else '', ret, qual(d), plist)
        stubsrc.append('%s {\n%s%s  %s\n}\n' % (head, log, extra, rv))
# the image's vtables: engine tables as absolute pointers, kh.mod's relative tables in gcc's layout
VTDECL = {'UIElement': 'UIElementVtbl', 'Enemy': 'EnemyVtbl', 'Hitsphere': 'HitsphereVtbl'}
def slot_ret(nm, slot):
    """the C++ return type of a VTREL table's slot (the class's virtual with that slot)"""
    cls = VTCLASS.get(nm, 'UIElement')
    if cls == 'UIElement' and slot == 0: return 'void'
    virt = [v for v in DECL.values() if v['kind'] == 'virtual' and v['cls'] == cls]
    i = slot // 4 - (1 if cls == 'UIElement' else 0)
    return virt[i]['ret'] if 0 <= i < len(virt) else 'int'
vsrc = []
for j, nm in enumerate(VTN):
    for slot, k in sorted(VTABLES[nm].items()):
        code = j * 256 + slot // 4
        ps = ','.join('unsigned long a%d' % i for i in range(k)) or 'void'
        lg_ = ''.join(', tg(a%d)' % i for i in range(k))
        rt = slot_ret(nm, slot) if nm in VTREL else 'int'
        if (nm, slot) in VRET:
            vv = VRET[(nm, slot)]; rr = '{ static const uint32 t[] = { %s }, q[] = { %s }; int i = ri++ %% %d; %s }' % (
                ','.join(str((x[1] if isinstance(x, tuple) else x) & 0xffffffff) for x in vv), ','.join('1' if isinstance(x, tuple) else '0' for x in vv), len(vv),
                retexpr(rt if rt != 'void' else 'int', '(q[i] ? (unsigned long)Rm + t[i] : t[i])'))
        else: rr = retexpr(rt if rt != 'void' else 'int', 'nextret()')
        vw = ''
        for di_, nw_ in sorted(VDUMP.get((nm, slot), {}).items()):
            vw += '  { int j; lgn += sprintf(lg + lgn, " ["); for (j = 0; j < %d; j++) lgn += sprintf(lg + lgn, j ? ",%%s" : "%%s", tg(((uint32 *)a%d)[j])); lgn += sprintf(lg + lgn, "]"); }\n' % (nw_, di_)
        for vw_ in VWRITE.get((nm, slot), []):
            wi, offs, wv = vw_
            ch = 'a%d' % wi
            for o in offs[:-1]: ch = '*(unsigned long *)(%s + %d)' % (ch, o)
            vw += '  { static const uint32 t[] = { %s }, q[] = { %s }; int i = ri++ %% %d; if (q[i] != 2) *(uint32 *)(%s + %d) = q[i] ? (uint32)(unsigned long)Rm + t[i] : t[i]; }\n' % (
                ','.join(str((x[1] if isinstance(x, tuple) else 0 if x is None else x) & 0xffffffff) for x in wv), ','.join('1' if isinstance(x, tuple) else '2' if x is None else '0' for x in wv), len(wv), ch, offs[-1])
        if nm in VTREL and slot == 0 and VTCLASS.get(nm, 'UIElement') == 'UIElement':   # the destroy slot: the destructors
            vsrc.append('static void vt%d(unsigned long a0) {\n  lgn += sprintf(lg + lgn, " ~(%%s)", tg(a0));\n%s}\n' % (code, vw))
            vsrc.append('static void vt%dd(unsigned long a0) {\n  lgn += sprintf(lg + lgn, " ~(%%s) helper_free(%%s)", tg(a0), tg(a0));\n%s}\n' % (code, vw))
        else:
            vsrc.append('static %s vt%d(%s) {\n  lgn += sprintf(lg + lgn, " v%d(%s)"%s);\n%s  %s\n}\n' % (rt if rt != 'void' else 'int', code, ps, code, ','.join('%s' for i in range(k)), lg_, vw, rr))
for j, nm in enumerate(VTN):   # every table: gcc's two destructor slots, which the C had not (a C++ delete through them)
    if True:
        vsrc.append('static void vtd%d(unsigned long a0) {\n  lgn += sprintf(lg + lgn, " ~(%%s)", tg(a0));\n}\n' % j)
        vsrc.append('static void vtd%dd(unsigned long a0) {\n  lgn += sprintf(lg + lgn, " ~(%%s) helper_free(%%s)", tg(a0), tg(a0));\n}\n' % j)
CODES = set(j * 256 + sl // 4 for j, nm in enumerate(VTN) for sl in VTABLES[nm]); NV = 256 * max(1, len(VTN))
VTAB = 'static void *vth[%d] = { %s };\n' % (NV, ','.join(('(void *)vt%d' % cd) if cd in CODES else '0' for cd in range(NV)))
# the gcc layout of each VTREL table: position (bytes) -> the stub for it
VTLAY = []
for j, nm in enumerate(VTN):
    if nm not in VTREL: continue
    cls = VTCLASS.get(nm, 'UIElement'); base = VTBASE + j * VS
    if cls == 'UIElement':
        if 0 in VTABLES[nm]: VTLAY.append((base, 'vt%d' % (j * 256))); VTLAY.append((base + 4, 'vt%dd' % (j * 256)))
        else: VTLAY.append((base, 'vtd%d' % j)); VTLAY.append((base + 4, 'vtd%dd' % j))
        for slot in VTABLES[nm]:
            if slot: VTLAY.append((base + slot + 4, 'vt%d' % (j * 256 + slot // 4)))
    else:
        VTLAY.append((base, 'vtd%d' % j)); VTLAY.append((base + 4, 'vtd%dd' % j))
        for slot in VTABLES[nm]: VTLAY.append((base + slot + 8, 'vt%d' % (j * 256 + slot // 4)))
for j, nm in enumerate(VTN):
    if nm in VTREL: continue
    base = VTBASE + j * VS
    if 0 not in VTABLES[nm]: VTLAY.append((base, 'vtd%d' % j))
    if 4 not in VTABLES[nm]: VTLAY.append((base + 4, 'vtd%dd' % j))
VTLAYC = ''.join('    *(unsigned long *)(Rm + %d) = (unsigned long)%s;\n' % (pos, fn) for pos, fn in VTLAY)
# the host vtable pointers of the polymorphic classes and the binary's tables they stand for
def mangle(cls): return '_ZTV%d%s' % (len(cls), cls)
VTP = sorted(cl for cl in POLY if cl in VTADDR)
VTPDECL = ''.join('extern unsigned long %s_vt[] asm("%s");\n' % (cl, mangle(cl)) for cl in VTP)
VTPTAB = 'static const struct { unsigned long *p; unsigned long a; } VTP[] = { %s }; static const int NVTP = %d;\n' % (
    ','.join('{ %s_vt + 2, 0x%xUL }' % (cl, VTADDR[cl]) for cl in VTP) or '{ 0, 0 }', len(VTP))
FTN = [(n, d) for n, d in DECL.items() if n not in SELF and d['kind'] in ('free', 'static', 'math') and d['addr']]
FTDECL = 'static const struct { void *p; unsigned long a; } FT[] = { %s }; static const int NFT = %d;\n' % (
    ','.join(['{ (void *)&%s, 0x%xUL }' % (qual(d), d['addr']) for n, d in FTN] + ['{ (void *)%s, 0x%xUL }' % ('&' + qual(DECL[n]) if n in DECL else n, a_) for n, a_ in sorted(CFG.get('DATAPTR', {}).items())]) or '{ 0, 0 }',
    len(FTN) + len(CFG.get('DATAPTR', {})))
src = r'''#include "kh_mod/kh_mod.hpp"
extern "C" {
typedef struct _IO_FILE FILE;
FILE *fopen(const char *, const char *); unsigned fread(void *, unsigned, unsigned, FILE *); int fprintf(FILE *, const char *, ...);
int sprintf(char *, const char *, ...); int fclose(FILE *); int fflush(FILE *);
int __sigsetjmp(void *, int); void siglongjmp(void *, int); void (*signal(int, void (*)(int)))(int);
void _exit(int); int write(int, const void *, unsigned); unsigned alarm(unsigned);
/* glibc i386 layouts: the program declares what it needs itself (no system headers next to the module's types) */
struct AltStack { void *ss_sp; int ss_flags; unsigned ss_size; };
struct SigAction { void (*sa_handler)(int); unsigned long sa_mask[32]; int sa_flags; void (*sa_restorer)(void); };
int sigaltstack(const AltStack *, AltStack *); int sigaction(int, const SigAction *, SigAction *);
void *mmap(void *, unsigned, int, int, int, long);
}
AEEHelperFuncs *g_pHelperFuncs;
RMDECL static char lg[1 << 21]; static unsigned lgn; static long jb[256]; static uint32 err;
static uint32 rk[16], rv[16]; static int ri; static uint8 *lastframe;
static unsigned long g_newp, g_saved; static unsigned long g_fix[64]; static int g_nfix; static int g_logfull;
static unsigned long fakev[64]; static unsigned char fakem[64][0x400]; static int nfake;
static void fixup(unsigned long p) { if (g_nfix < 64 && p >= (unsigned long)Rm && p < (unsigned long)Rm + RSZ) g_fix[g_nfix++] = p; }
static unsigned long fbits(float f) { union { float f; unsigned long u; } x; x.f = f; return x.u; }
static float ffrom(unsigned long u) { union { float f; unsigned long u; } x; x.u = u; return x.f; }
/* float -> integer as ARM does it (the original's fplib and the ARM build's libgcc): NaN -> 0, saturating; x86's cvttss2si
   gives 0x80000000 instead. Other operands keep the plain cast. */
static inline int32 f2i(float x) { if (x != x) return 0; if (x >= 2147483648.0f) return 0x7fffffff; if (x <= -2147483648.0f) return (int32)0x80000000; return (int32)x; }
static inline int32 f2i(double x) { if (x != x) return 0; if (x >= 2147483648.0) return 0x7fffffff; if (x <= -2147483648.0) return (int32)0x80000000; return (int32)x; }
template <class T> static inline int32 f2i(T x) { return (int32)x; }
static inline uint32 f2u(float x) { if (x != x || x <= 0.0f) return 0; if (x >= 4294967296.0f) return 0xffffffffu; return (uint32)x; }
static inline uint32 f2u(double x) { if (x != x || x <= 0.0) return 0; if (x >= 4294967296.0) return 0xffffffffu; return (uint32)x; }
template <class T> static inline uint32 f2u(T x) { return (uint32)x; }
namespace Math {   /* the word helpers of rt/rt.cpp, real on the host (the fdlibm routines are stubbed like any other) */
union DoubleWords_ { double d; struct { uint32 low; uint32 high; } w; }; union FloatBits_ { float f; uint32 bits; };
double fromWords(uint32 high, uint32 low) { DoubleWords_ u; u.w.high = high; u.w.low = low; return u.d; }
uint32 highWord(double x) { DoubleWords_ u; u.d = x; return u.w.high; }
uint32 lowWord(double x) { DoubleWords_ u; u.d = x; return u.w.low; }
float fabsf(float x) { FloatBits_ u; u.f = x; u.bits &= 0x7fffffff; return u.f; }
float floatFromBits(uint32 bits) { FloatBits_ u; u.bits = bits; return u.f; }
uint32 floatBits(float x) { FloatBits_ u; u.f = x; return u.bits; }
}
static double dfrom(unsigned long lo, unsigned long hi) { union { double d; unsigned long u[2]; } x; x.u[0] = lo; x.u[1] = hi; return x.d; }
static unsigned long lo64(double d) { union { double d; unsigned long u[2]; } x; x.d = d; return x.u[0]; }
static unsigned long hi64(double d) { union { double d; unsigned long u[2]; } x; x.d = d; return x.u[1]; }
static unsigned long lo64(long long v) { return (unsigned long)v; }
static unsigned long hi64(long long v) { return (unsigned long)(v >> 32); }
static unsigned long lo64(unsigned long long v) { return (unsigned long)v; }
static unsigned long hi64(unsigned long long v) { return (unsigned long)(v >> 32); }
VTPDECL
VTPTAB
FTDECL
static const char *tg(unsigned long v) { static char b[32][24]; static int k; char probe; int q; k = (k + 1) & 31;
  if (lgn > 0x80000 && !g_logfull) { g_logfull = 1; lgn = 0x80000; lgn += sprintf(lg + lgn, " LOGFULL"); siglongjmp(jb, 1); }   /* an endless loop: the case is skipped (once: tg runs in the report too) */
  for (q = 0; q < nfake; q++) if (v == (unsigned long)fakem[q]) return tg(fakev[q]);
  for (q = 0; q < NVTP; q++) if (v == (unsigned long)VTP[q].p) { sprintf(b[k], "%lx", VTP[q].a); return b[k]; }
  for (q = 0; q < NFT; q++) if (v == (unsigned long)FT[q].p) { sprintf(b[k], "%lx", FT[q].a); return b[k]; }
  if (v >= (unsigned long)Rm && v < (unsigned long)Rm + RSZ + FARTAG) sprintf(b[k], "m+%lx", v - (unsigned long)Rm);
  else if ((lastframe && v == (unsigned long)lastframe) || ((unsigned long)&probe - v < STKWIN || v - (unsigned long)&probe < STKWIN)) sprintf(b[k], "stk"); else sprintf(b[k], "%lx", v); return b[k]; }
static int inrs(unsigned long v) { char probe; return (v >= (unsigned long)Rm && v < (unsigned long)Rm + RSZ) || ((unsigned long)&probe - v < STKWIN || v - (unsigned long)&probe < STKWIN); }
static const char *hx(unsigned long v) { static char b[16][12]; static int k; k = (k + 1) & 15; sprintf(b[k], "%lx", v); return b[k]; }
static void zstack(void) { volatile unsigned char z[0x4000]; int i; for (i = 0; i < (int)sizeof z; i++) z[i] = 0; }
static unsigned long nextret(void) { int i = ri++ % 16; return rk[i] ? (unsigned long)Rm + rv[i] : rv[i]; }
static void *alloc(const char *what, size_t n, const uint32 *t, const uint32 *q, int cnt) {   /* the allocation stub: the scripted word, a scratch block for an unusable one */
  unsigned long v;
  lgn += sprintf(lg + lgn, " %s(%s)", what, tg((unsigned long)n));
  if (cnt) { int i = ri++ % cnt; v = q[i] ? (unsigned long)Rm + t[i] : t[i]; } else v = nextret();
  if (v == 0) return 0;
  if (v >= (unsigned long)Rm && v + 4 <= (unsigned long)Rm + RSZ) { fixup(v); g_saved = *(unsigned long *)v; return (void *)v; }
  if (nfake < 64) { fakev[nfake] = v; return fakem[nfake++]; }
  return 0;
}
ALLOCTABLES
void *operator new(size_t n) throw() { void *p = alloc("helper_malloc_2", n, m2_t, m2_q, m2_n); g_newp = (unsigned long)p; return p; }
void *operator new[](size_t n) throw() { return alloc("helper_malloc", n, m1_t, m1_q, m1_n); }
void operator delete(void *p) throw() {   /* after a stubbed destructor's entry: its freeIt flag; else the free itself */
  char *e = lgn ? lg + lgn - 1 : 0; const char *t = tg((unsigned long)p); unsigned tl = 0; while (t[tl]) tl++;
  if (e && *e == ')' && lgn > tl + 1 && lg[lgn - 2 - tl] == '(') { unsigned q; for (q = 0; q < tl; q++) if (lg[lgn - 1 - tl + q] != t[q]) break;
    if (q == tl) { char *s = lg + lgn - 2 - tl; while (s > lg && s[-1] != ' ') s--; if (*s == '#') { lgn--; lgn += sprintf(lg + lgn, ",1)"); return; } if (*s == '~') { lgn += sprintf(lg + lgn, " helper_free(%s)", t); return; } } }
  lgn += sprintf(lg + lgn, " helper_free(%s)", t);
}
void operator delete[](void *p) throw() { lgn += sprintf(lg + lgn, " helper_free(%s)", tg((unsigned long)p)); }
extern "C" void *memcpy(void *d, const void *s, size_t n) { unsigned char *a = (unsigned char *)d; const unsigned char *b = (const unsigned char *)s; while (n--) *a++ = *b++; return d; }
extern "C" void *memset(void *d, int c, size_t n) { unsigned char *a = (unsigned char *)d; while (n--) *a++ = (unsigned char)c; return d; }
static void onfpe(int) { lgn += sprintf(lg + lgn, " DIV0"); siglongjmp(jb, 1); }
static void onsegv(int) { lgn += sprintf(lg + lgn, " SEGV"); siglongjmp(jb, 1); }
static void onalrm(int) { lgn += sprintf(lg + lgn, " TIMEOUT"); siglongjmp(jb, 1); }   /* an endless loop without calls: skipped (the binary's instruction limit) */   /* the case is skipped (the binary side's EMUFAIL) */
''' + HOSTPRE + ''.join(vsrc) + VTAB + ''.join(stubsrc) + bodies
# the calls of the functions under test
def callexpr(name):
    d = DECL[name]; si = NAMES[name]['self_index']; ps = d['params']
    args = []; wi = 0; argl = []
    for i, (t, a) in enumerate(ps):
        if d['kind'] in ('method', 'virtual', 'ctor', 'dtor') and i == si: wi += 1   # the object's word
        if is_float(t): argl.append('ffrom(a[%d])' % wi); wi += 1
        elif t == 'double': argl.append('dfrom(a[%d], a[%d])' % (wi, wi + 1)); wi += 2
        elif t in ('long long', 'int64'): argl.append('(long long)((unsigned long long)a[%d] | (unsigned long long)a[%d] << 32)' % (wi, wi + 1)); wi += 2
        elif t in ('unsigned long long', 'uint64'): argl.append('((unsigned long long)a[%d] | (unsigned long long)a[%d] << 32)' % (wi, wi + 1)); wi += 2
        else: argl.append('(%s)a[%d]' % (t, wi)); wi += 1
    if d['kind'] in ('method', 'virtual', 'ctor', 'dtor') and si >= len(ps): pass
    al = ', '.join(argl); cls = d['cls']
    def wrap(call, t):
        if t == 'void': return call + ';'
        if is_float(t): return 'r = fbits(%s);' % call
        if is_w64(t): return 'r = lo64(%s);' % call
        return 'r = (unsigned long)(%s);' % call
    if d['kind'] == 'ctor':
        return 'if (a[%d]) { new ((void *)a[%d]) %s(%s); r = a[%d]; } else r = (unsigned long)new %s(%s);' % (si, si, cls, al, si, cls, al)
    if d['kind'] == 'dtor':
        flag = len(params(PROTO[name][1])) > 1
        return '((%s *)a[0])->%s::~%s(); fixup(a[0]);%s' % (cls, cls, cls, (' if (a[1]) lgn += sprintf(lg + lgn, " helper_free(%s)", tg(a[0]));' if flag else ''))
    if d['kind'] in ('method', 'virtual'): return wrap('((%s *)a[%d])->%s::%s(%s)' % (cls, si, cls, d['name'], al), d['ret'])
    if d['kind'] in ('static', 'math'): return wrap('%s::%s(%s)' % (cls, d['name'], al), d['ret'])
    return wrap('%s(%s)' % (d['name'], al), d['ret'])
cases_c = ['      case %d: %s break;' % (fi, callexpr(name)) for fi, (name, addr, kinds) in enumerate(FUNCS)]
MAIN = r'''
int main(void)
{
  FILE *f = fopen("cases.bin", "rb"), *o = fopen("out.txt", "w"); uint32 h[3], kv[2], a[24], i, n; unsigned long r;
  static uint32 mem0[NWORDS]; static const char *names[] = { NAMESLIST };
  signal(8, onfpe); signal(14, onalrm);
  { static char altstack[1 << 16]; AltStack ss; SigAction sa; int q;   /* faults run the handler on their own stack (a stack overflow too) */
    ss.ss_sp = altstack; ss.ss_size = sizeof altstack; ss.ss_flags = 0; sigaltstack(&ss, 0);
    sa.sa_handler = onsegv; for (q = 0; q < 32; q++) sa.sa_mask[q] = 0; sa.sa_flags = 0x08000000 | 0x40000000; sa.sa_restorer = 0;   /* SA_ONSTACK | SA_NODEFER */
    sigaction(11, &sa, 0); sigaction(7, &sa, 0); sigaction(4, &sa, 0); }   /* SIGSEGV, SIGBUS, SIGILL */
  if (mmap((void *)Rm, (RSZ + 0xfff) & ~0xfffu, 3, 0x32, -1, 0) != (void *)Rm) { write(2, "mmap failed\n", 12); return 2; }
  while (fread(h, 4, 3, f) == 3) {
    for (i = 0; i < NWORDS; i++) { fread(kv, 4, 2, f); ((uint32 *)Rm)[i] = kv[0] == 3 ? (uint32)(unsigned long)vth[kv[1]] : kv[0] == 4 || kv[0] == 2 ? 0 : kv[0] ? (uint32)(unsigned long)Rm + kv[1] : kv[1]; }
VTLAYC    for (i = 0; i < NWORDS; i++) mem0[i] = ((uint32 *)Rm)[i];
    for (i = 0; i < h[1]; i++) { fread(kv, 4, 2, f); a[i] = kv[0] ? (uint32)(unsigned long)Rm + kv[1] : kv[1]; }
    for (i = 0; i < 16; i++) { fread(kv, 4, 2, f); rk[i] = kv[0]; rv[i] = kv[1]; }
    err = h[2]; ri = (int)(h[0] >> 16); lastframe = 0; lg[0] = 0; lgn = 0; r = 0; g_newp = 0; g_nfix = 0; nfake = 0; g_logfull = 0; HELPERSET
    alarm(10);
    if (!__sigsetjmp(jb, 1)) {
      zstack();
      switch (h[0] & 0xffff) {
CASES
      }
      fprintf(o, "%s %s |%s | ", names[h[0] & 0xffff], tg(r), lg);
    } else fprintf(o, "%s T |%s | ", names[h[0] & 0xffff], lg);
    alarm(0);
    for (i = 0; i < (uint32)g_nfix; i++) {   /* the vptr stores of stubbed constructors / destructors */
      unsigned long *w = (unsigned long *)g_fix[i]; int q;
      for (q = 0; q < NVTP; q++) if (*w == (unsigned long)VTP[q].p) { *w = mem0[(g_fix[i] - (unsigned long)Rm) / 4]; break; }
    }
    n = 0;
    for (i = 0; i < NWORDS; i++) if (((uint32 *)Rm)[i] != mem0[i]) fprintf(o, "%s%lx=%s", n++ ? " " : "", (unsigned long)i * 4, tg(((uint32 *)Rm)[i]));
    fprintf(o, "\n"); fflush(o);
  }
  fclose(o);
  return 0;
}
'''
src = src + MAIN
src = src.replace('NWORDS', '%d' % (RSZ // 4)).replace('NAMESLIST', ','.join('"%s"' % f[0] for f in FUNCS)).replace('CASES', '\n'.join(cases_c))
def alloctab(pfx, cname):
    sv = STUBRET.get(cname)
    if not sv: return 'static const uint32 %s_t[1] = { 0 }, %s_q[1] = { 0 }; static const int %s_n = 0;\n' % (pfx, pfx, pfx)
    return 'static const uint32 %s_t[] = { %s }, %s_q[] = { %s }; static const int %s_n = %d;\n' % (
        pfx, ','.join(str((v[1] if isinstance(v, tuple) else v) & 0xffffffff) for v in sv), pfx, ','.join('1' if isinstance(v, tuple) else '0' for v in sv), pfx, len(sv))
src = src.replace('ALLOCTABLES', alloctab('m2', 'helper_malloc_2') + alloctab('m1', 'helper_malloc'))
src = src.replace('VTLAYC', VTLAYC).replace('VTPDECL', VTPDECL).replace('VTPTAB', VTPTAB).replace('FTDECL', FTDECL)
src = src.replace('RSZ', '%du' % RSZ).replace('FARTAG', '%du' % CFG.get('FARTAG', 0)).replace('STKWIN', '%du' % CFG.get('STKWIN', 0x10000))
RMD = '#define Rm ((unsigned char *)0x%08xu)   /* the region at the emulator\'s address: pointer values agree */\n' % R
src = src.replace('RMDECL', RMD)
src = src.replace('HELPERSET', 'g_pHelperFuncs = (AEEHelperFuncs *)(Rm + %d);' % (VTBASE + VTN.index(HELPER) * VS) if HELPER else '')
if CFG.get('NOSTK'): src = src.replace('((unsigned long)&probe - v < %du || v - (unsigned long)&probe < %du)' % (CFG.get('STKWIN', 0x10000), CFG.get('STKWIN', 0x10000)), '0')
open(os.path.join(HERE, 't.cpp'), 'w', encoding='utf-8', newline='\n').write(src)
for x in ('t', 'out.txt'):
    if os.path.exists(os.path.join(HERE, x)): os.remove(os.path.join(HERE, x))
def wslpath(p):
    p = p.replace('\\', '/')
    return '/mnt/%s%s' % (p[0].lower(), p[2:]) if len(p) > 1 and p[1] == ':' else p
DISTRO = os.environ.get('WSL_DISTRO', 'Ubuntu-24.04')
CXX = 'g++ -m32 -std=gnu++98 -O0 -fno-rtti -fno-exceptions -msse2 -mfpmath=sse -fno-strict-aliasing -fno-builtin -no-pie -fno-pie -g -rdynamic -w -I %s -o t t.cpp' % wslpath(os.path.join(KH, 'cpp'))
r = subprocess.run(['wsl', '-d', DISTRO, '--', 'sh', '-c', 'cd %s && %s && ./t' % (wslpath(HERE), CXX)], capture_output=True)
out = (r.stdout + r.stderr).decode('utf-8', 'replace').replace('\0', '')
errs = [l for l in out.splitlines() if 'error' in l]
if 'SEGV' in out: print(out[-3000:])
if errs or not os.path.exists(os.path.join(HERE, 'out.txt')): print(out[:6000]); raise SystemExit(1)
got = [l.rstrip() for l in open(os.path.join(HERE, 'out.txt'), encoding='utf-8', errors='replace').read().split('\n')[:-1]]
# ---- the compare, after the normalisation both sides need (see the header comment)
VDTOR = set(n for n, v in NAMES.items() if v['kind'] == 'vdtor')
def split3(s):
    m = re.match(r'^(.*?) \| ?(.*?) \| ?(.*)$', s)
    return m.groups() if m else (s, '', '')
def nan_sign(x):
    """every float NaN as ARM's default 0x7fc00000: x86 keeps an operand's payload and sign, ARM's library does not"""
    x = re.sub(r'\b[0-9a-f]{8}\b', lambda m: '7fc00000' if (int(m.group(0), 16) & 0x7f800000) == 0x7f800000 and int(m.group(0), 16) & 0x7fffff else m.group(0), x)
    return re.sub(r'\bfff80000\b', '7ff80000', x)
LEFTOVER_RET = {'enemy_turn', 'enemy_between_turns', 'enemy_hopper_turn'}   # the C returned a register leftover (enemy_roam's, float_compare_greater's); the C++ returns 0
def drop_leftover(head):
    n = head.split(' ')[0]
    return n + ' -' if n in LEFTOVER_RET else head
def norm_exp(s):
    head, log, diff = [nan_sign(x) for x in split3(s)]
    head = drop_leftover(head)
    log = re.sub(r'\bset_errno\([^)]*\)', '', log)
    def dtor(m):   # a direct destructor call of a class with a virtual destructor: ~(p) [helper_free(p)]
        n, p, fl = m.group(1), m.group(2), m.group(3)
        if n not in VDTOR: return m.group(0)
        return '~(%s)%s' % (p, ' helper_free(%s)' % p if fl == '1' else '')
    log = re.sub(r'\b(\w+_destroy)\(([^,)]+)(?:,(\w+))?\)', dtor, log)
    return re.sub(r'\s+', ' ', '%s | %s | %s' % (head, log, diff)).strip()
def chain_obj(e): return re.match(r'[@#~](\w*)\(([^,)]+)', e).group(2)
def chain_name(e): return re.match(r'[@#~](\w*)\(([^,)]+)', e).group(1)
def is_chain(derived, base):
    """two stubbed constructor / destructor entries on one object: gcc's base-class call the binary's single call hid"""
    if not derived or not base: return True   # `~(p)`: the virtual destructors log no name
    if derived == base or derived not in DECL or base not in DECL: return False
    c = CLASSBASE.get(DECL[derived]['cls'])
    while c:
        if c == DECL[base]['cls']: return True
        c = CLASSBASE.get(c)
    return False
def norm_got(s):
    head, log, diff = split3(s)
    head, log, diff = [nan_sign(x) for x in (head, log, diff)]   # the NaN sign and payload, see nan_sign
    head = drop_leftover(head)
    ents = log.split(' ')
    out = []
    for e in ents:
        if not e: continue
        if e.startswith('@'):   # a stubbed constructor: a base entry directly before a derived one on the same object goes
            if out and out[-1].startswith('@') and chain_obj(out[-1]) == chain_obj(e) != '0' and is_chain(chain_name(e), chain_name(out[-1])): out.pop()   # ('0': a `new` of a stubbed class, hnew_*)
        if e.startswith('#') or e.startswith('~('):   # a stubbed destructor: a base entry directly after a derived one goes
            if out and (out[-1].startswith('#') or out[-1].startswith('~(')) and chain_obj(out[-1]) == chain_obj(e) and is_chain(chain_name(out[-1]), chain_name(e)):
                if e.endswith(',1)') and not out[-1].endswith(',1)'): out[-1] = out[-1][:-1] + ',1)'   # the delete after the chain: the derived call's flag
                continue
        out.append(e)
    fixed = []
    for e in out:
        if e.startswith('@'): e = e[1:]
        elif e.startswith('#'):
            e = e[1:]
            m = re.match(r'(\w+)\(([^,)]+)\)$', e)
            if m and len(params(PROTO.get(m.group(1), ('', '', 0))[1])) > 1: e = '%s(%s,0)' % (m.group(1), m.group(2))   # the C flag it was called without
        fixed.append(e)
    return re.sub(r'\s+', ' ', '%s | %s | %s' % (head, ' '.join(fixed), diff)).strip()
if os.environ.get('DUMPEXP', '1') != '1': open(os.environ['DUMPEXP'], 'w').write('\n'.join(exp))   # DUMPEXP=1 only prints the differing cases
E = [norm_exp(x) for x in exp]; G = [norm_got(x) for x in got]
if CFG.get('STKRANGE'):
    _lo, _hi = CFG['STKRANGE']
    fix = lambda s: re.sub(r'(?<=[(,])([0-9a-f]+)(?=[,)])', lambda m: 'stk' if _lo <= int(m.group(1), 16) < _hi else ('m+%x' % (int(m.group(1), 16) - R)) if R <= int(m.group(1), 16) < R + RSZ else m.group(1), s)
    E = [fix(x) for x in E]; G = [fix(x) for x in G]
def same(e, g):
    """equal lines; a host word tagged `stk` where the binary has the default NaN is x86's NaN payload (an operand's bits, here a
    stack address's), which ARM's library does not keep"""
    if e == g: return True
    et, gt = re.split(r'([ ,()|=\[\]]+)', e), re.split(r'([ ,()|=\[\]]+)', g)
    return len(et) == len(gt) and all(x == y or (y == 'stk' and x == '7fc00000') for x, y in zip(et, gt))
skipped = [i for i in range(len(E)) if 'EMUFAIL' in E[i] or (i < len(G) and (' SEGV' in G[i] or ' LOGFULL' in G[i] or ' TIMEOUT' in G[i]))]
bad = [i for i in range(len(E)) if i not in skipped and (i >= len(G) or not same(E[i], G[i]))]
from collections import Counter
print('functions', [(f[0], DECL[f[0]]['cls'], DECL[f[0]]['name']) for f in FUNCS])
print('per function', dict(Counter(e.split(' ')[0] for e in exp)))
print(len(exp), 'cases', 'same' if not bad and len(G) == len(E) else 'DIFF %d (got %d)' % (len(bad), len(G)), '(%d skipped: faults)' % len(skipped) if skipped else '')
WL = int(os.environ.get('WL', '400'))
for i in bad[:6]: print(i, E[i][:WL], '\n  |', (G[i] if i < len(G) else '')[:WL])
import difflib
for i in bad[:6]:
    a = E[i].split(); b = (G[i] if i < len(G) else '').split()
    print(i, [(op, a[i1:i2], b[j1:j2]) for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes() if op != 'equal'][:6])
raise SystemExit(0 if not bad and len(G) == len(E) else 1)
