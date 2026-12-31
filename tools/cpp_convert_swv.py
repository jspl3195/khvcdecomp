#!/usr/bin/env python3
"""cpp_convert_swv.py: generates the C++98 tree cpp/swv21brew from the C listing swv21brew.c / swv21brew.h /
swv_types.h / swv_vtables.h (the engine; libpng/ and zlib/ stay C).

The listing is ARM ADS C++ output read back as C: the native objects carry two vtable pointers (the class's
own table at +0, the RootInterface's at +4), every method is `swvClass_Method(object, ...)`, constructors are
`swvClass_Construct`, destructors `swvClass_Destroy(object, deleting)`, virtual calls go through
`(*(code *)(*(int32 *)(vtable + slot) + vtable))(object, ...)` (ROPI tables of offsets), and the compiler's
run-time (soft float swv_f* / swv_d*, __rt_sdiv, the array helpers swv_vec_*, operator new swv_New, the
this-adjusting thunks) appears as ordinary functions. This script turns them back into classes.

Run from anywhere: `python tools/cpp_convert_swv.py` (KH=<repository root> overrides the default). It
rewrites cpp/swv21brew/*; hand edits belong in the PATCHES table, not in the output. `--report` prints the
class model it derived and stops.
"""
import os, re, sys, json, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cpplib import (match_paren, split_args, segments, map_code, strip_parens, CAST, strip_casts, camel, float_lit, double_lit,
                    Field, parse_structs as _parse_structs, SIZES, sizeof as _sizeof, parse_params)

KH = os.environ.get('KH', os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(KH, 'cpp', 'swv21brew')
def rd(p): return open(os.path.join(KH, p), encoding='utf-8').read()
def wr(p, s):
    p = os.path.join(OUT, p); os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w', encoding='utf-8', newline='\n').write(s)
WARN = []
def warn(*a): WARN.append(' '.join(str(x) for x in a))

mod_c = rd('swv21brew.c'); mod_h = rd('swv21brew.h'); types_h = rd('swv_types.h'); vt_h = rd('swv_vtables.h')
brew_h = rd('brew_types.h'); common_h = rd('common.h')

# ---------------------------------------------------------------- the headers
STRUCTS = collections.OrderedDict()
def parse_structs(h): _parse_structs(h, STRUCTS, warn)
def sizeof(f): return _sizeof(f, STRUCTS, warn)
parse_structs(types_h)
for _st in STRUCTS.values():
    _pos = 0
    for _f in _st['fields']:
        if _f.offset is None: _f.offset = _pos
        _pos = _f.offset + sizeof(_f)
    if _st['size'] is None: _st['size'] = _pos

PROTO = collections.OrderedDict()   # name -> dict(ret, params, addr, comment)
for m in re.finditer(r'^([A-Za-z_][\w \*]*?)\s*\b(\w+)\s*\(([^;{]*?)\)\s*;\s*(?:/\*\s*(0x[0-9A-F]{8})(.*?)\*/)?', mod_h, re.M | re.S):
    PROTO[m.group(2)] = dict(ret=m.group(1).strip(), params=parse_params(m.group(3)), addr=int(m.group(4), 16) if m.group(4) else 0,
                             comment=(m.group(5) or '').strip())

# ---------------------------------------------------------------- the functions of swv21brew.c
class Func:
    def __init__(self, addr, banner, comment, ret, name, params, body):
        self.addr = addr; self.banner = banner; self.comment = comment; self.ret = ret; self.name = name
        self.params = params; self.body = body
        self.cls = None; self.kind = 'free'   # free | method | static | ctor | dtor | virtual | wrapper | glue | drop | math
        self.method = None; self.self_index = 0; self.const = False; self.drop_idx = set()   # drop_idx: parameters of stateless classes, dropped
        self.template = None   # the hand-written template this function is an instance of
FUNCS = collections.OrderedDict()
for u in re.split(r'(?=^/\* ==== 0x[0-9A-F]{8}  \(file offset 0x[0-9A-F]+\)  )', mod_c, flags=re.M)[1:]:
    bm = re.match(r'(/\* ==== (0x[0-9A-F]{8})  \(file offset 0x[0-9A-F]+\)  (\S+)[^\n]*\n)', u)
    banner, addr = bm.group(1), int(bm.group(2), 16)
    rest = u[bm.end():]
    sm = re.search(r'^([A-Za-z_][\w \*]*?)\s*\b(\w+)\s*\(([^{;]*?)\)\s*\n\n?\{', rest, re.M | re.S)
    if not sm: warn('no function in unit', banner.strip()); continue
    comment = rest[:sm.start()].rstrip('\n')
    bstart = sm.end() - 1
    bend = rest.index('\n}\n', bstart) + 2
    f = Func(addr, banner, comment, sm.group(1).strip(), sm.group(2), parse_params(sm.group(3)), rest[bstart:bend])
    FUNCS[f.name] = f
    if f.name not in PROTO or not PROTO[f.name]['addr']: PROTO[f.name] = dict(ret=f.ret, params=f.params, addr=addr, comment='')
def code_of(body): return ''.join(t for c, t in segments(body) if c)
CODE = {n: code_of(f.body) for n, f in FUNCS.items()}

# ---------------------------------------------------------------- the static vtables (swv_vtables.h)
class Table:
    def __init__(self, name, addr, slots, stored_by):
        self.name = name; self.addr = addr; self.slots = slots; self.stored_by = stored_by   # slots: [(offset, target, thunk, sub)]
        self.secondary = None; self.primary = None; self.cls = None
TABLES = collections.OrderedDict()
for cm, n, ln in re.findall(r'(/\* 0x[0-9A-F]{8},.*?\*/)\s*extern const int32 (VTABLE_[0-9A-F]{8})\[(\d+)\];', vt_h, re.S):
    head, body = cm.split(':', 1)
    stored = re.findall(r'\b(swv\w+|thunk_\w+)\b', head.split('stored by', 1)[1]) if 'stored by' in head else []
    slots = [(int(o, 16), tgt, bool(th), sub) for o, sub, _, th, tgt in
             re.findall(r'\+0x([0-9a-f]{2}) (?:\((VTABLE_[0-9A-F]+|\.Lsub_[0-9a-f]+) \+0x([0-9a-f]{2})\) )?(thunk -> )?(\w+)', body)]
    TABLES[n] = Table(n, int(n[7:], 16), slots, stored)
# a primary table whose declaration runs on into its secondary block (.Lsub entries): split it
for t in list(TABLES.values()):
    k = next((i for i, s in enumerate(t.slots) if s[3] and s[3].startswith('.Lsub')), None)
    if k is not None:
        sec = Table(t.name + '_SEC', t.addr + 4 * k, [(o - 4 * k, tg, th, None) for o, tg, th, _ in t.slots[k:]], [])
        t.slots = t.slots[:k]; t.secondary = sec; sec.primary = t
# a table that starts where another ends and holds the other's destructor as a thunk / its GetType: the secondary
for t in TABLES.values():
    if t.secondary or t.primary: continue
    for p in TABLES.values():
        if p is t or p.primary or p.secondary: continue
        if t.addr == p.addr + 4 * len(p.slots) and t.slots and (t.slots[0][2] or (t.slots[0][1] == p.slots[0][1])) and \
           re.sub(r'^thunk -> ', '', t.slots[0][1]) == p.slots[0][1]:
            p.secondary = t; t.primary = p; break
PRIMARY = [t for t in TABLES.values() if not t.primary]
SECONDARY_OF = {t.secondary.name: t.name for t in PRIMARY if t.secondary and t.secondary.name in TABLES}
ROOT_TABLE, ROOT_IFACE = 'VTABLE_0100203C', 'VTABLE_01001E5C'

# ---------------------------------------------------------------- the classes
def prefix_of(name):
    m = re.match(r'(swv[A-Z][A-Za-z0-9]*)_(\w+)$', name)
    return (m.group(1), m.group(2)) if m else (None, None)
# the class a primary table belongs to: the prefix of its slot-0 destructor (a few by hand)
TABLE_CLASS_OVERRIDE = {'VTABLE_01001DF0': 'ProceduralImageArray', 'VTABLE_0100203C': 'RootObject', 'VTABLE_01001E5C': 'RootInterface',
                        'VTABLE_01002558': 'CleanupFrame', 'VTABLE_01002540': 'CleanupObjectArray', 'VTABLE_01002410': 'M3GReader',
                        'VTABLE_01002248': 'RayIntersectionBase'}
def table_class(t):
    if t.name in TABLE_CLASS_OVERRIDE: return TABLE_CLASS_OVERRIDE[t.name]
    p, suf = prefix_of(t.slots[0][1]) if t.slots else (None, None)
    return p[3:] if p else None
CLASS_TABLE = collections.OrderedDict()   # class -> primary Table
for t in PRIMARY:
    c = table_class(t)
    if c is None: warn('table without a class', t.name); continue
    if c in CLASS_TABLE: warn('two primary tables for', c, CLASS_TABLE[c].name, t.name)
    CLASS_TABLE[c] = t; t.cls = c
    if t.secondary: t.secondary.cls = c
TABLE_OF_CLASS = {c: t.name for c, t in CLASS_TABLE.items()}

class Cls:
    def __init__(self, name, prefix):
        self.name = name; self.prefix = prefix; self.base = None; self.iface = False   # iface: RootInterface at +4
        self.table = CLASS_TABLE.get(name); self.size = None; self.sizes = collections.Counter()
        self.fields = collections.OrderedDict()   # offset -> Field-like dict(type, name, kind, comment, member class)
        self.members = {}        # offset -> (class, count) embedded objects
        self.methods = []; self.virtuals = collections.OrderedDict()   # method -> Func declared here
        self.ctor = None; self.dtor = None; self.new = None; self.abstract = False
        self.struct = None       # a swv_types.h struct giving the layout (SwvKeyframeSequence)
CLASSES = collections.OrderedDict()
def get_class(name, prefix=None):
    if name not in CLASSES: CLASSES[name] = Cls(name, prefix or 'swv' + name)
    return CLASSES[name]
for c, t in CLASS_TABLE.items(): get_class(c)
# classes without a vtable: a Construct / Destroy pair or a family of methods on `uint8 *x`
NO_VTABLE_CLASSES = ['Vec3', 'RaySegment', 'ClipVertex', 'SkinBoneEntry', 'RendererVertex', 'VertexStageVector', 'RendererLight',
                     'SkinBoneSet', 'LightEntry', 'VertexStageEntry', 'EngineMarker', 'EmptyObject', 'ProceduralImageEntry',
                     'Picker', 'PickState', 'Skin', 'ErrorFrames', 'ErrorFrame', 'Sink', 'Archive', 'ArchiveEntry', 'Ext',
                     'FixedMatrix', 'FixedVector', 'Colour', 'Quaternion', 'Inflater', 'Png', 'M3G', 'Obj', 'Factory', 'Alignment',
                     'EngineState', 'CleanupHolder', 'Matrix4', 'AnimationTrackList', 'TransformComponents', 'NodeAlignment']
for c in NO_VTABLE_CLASSES: get_class(c)

# ---- constructors the compiler inlined into factories: `v = swv_New(size); if (v != NULL) { tables, stores, member
#      constructions }` of a class without a Construct function -> a synthesised swvX_Construct, called from the factory
SYNTH_CTORS = {}   # class -> (Func, normalised statements)
def _top_statements(block, ind):
    """the statements of a block at indentation ind (a for block with its body is one statement)"""
    out = []
    for line in block.split('\n'):
        if line.startswith(ind) and len(line) > len(ind) and not line[len(ind)].isspace() and not line.strip().startswith('}') and (not out or out[-1].count('{') <= out[-1].count('}')):
            out.append(line)
        elif out: out[-1] += '\n' + line
        else: out.append(line)
    return out
def _synth_ctors():
    loc_re = re.compile(r'^\s+((?:const )?[A-Za-z_]\w*(?:\s*\*+)?)\s*\b(\w+)(?:\[[^\]]*\])?\s*(?:=|;)', re.M)
    alloc_re = re.compile(r'(?:^\s+[\w ]+\*|\n\s+)(\w+) = \(([\w \*]+)\)(swv_New\w*|helper_malloc\w*)\((0x[0-9a-f]+|\d+)\);', re.M)
    for f in list(FUNCS.values()):
        pos = 0
        while True:
            am = alloc_re.search(f.body, pos)
            if not am: break
            pos = am.end()
            v, vt, alloc, size = am.groups()
            m = re.compile(r'\n(\s+)if \(%s != NULL\) \{\n(.*?)\n\1\}\n' % re.escape(v), re.S).search(f.body, am.end())
            if not m: continue
            nxt = alloc_re.search(f.body, am.end())
            if nxt and nxt.start() < m.start(): continue   # the variable is allocated again before its block
            indent, block = m.group(1), m.group(2)
            q = re.escape(v); ind2 = indent + '  '
            stmts = _top_statements(block, ind2)
            vt_locals = {}; take = 0; tables = []
            store_re = re.compile(r'^(?:%s\[(0x[0-9a-f]+|\d+)\]|\*\((?:u?int32|uint32 \*|int32 \*|uint8 \*|uint8 \*\*) \*\)\(?%s(?: \+ (0x[0-9a-f]+|\d+))?\)?) = (.*);$' % (q, q), re.S)
            for st in stmts:
                s1 = re.sub(r'\s*/\*.*?\*/\s*$', '', st.strip(), flags=re.S)
                tm = re.match(r'^(\w+) = \(uint32\)(VTABLE_[0-9A-F]+)(?: \+ \d+)?;$', s1)
                if tm and tm.group(1) != v: vt_locals[tm.group(1)] = tm.group(2); take += 1; continue
                sm = store_re.match(s1)
                if sm:
                    rhs = sm.group(3).strip()
                    vm = re.match(r'^\(uint32\)(VTABLE_[0-9A-F]+)(?: \+ \d+)?$', rhs)
                    lm = re.match(r'^(\w+)(?: \+ \d+)?$', rhs)
                    tn = vm.group(1) if vm else (vt_locals.get(lm.group(1)) if lm else None)
                    if tn:
                        if int(sm.group(1) or sm.group(2) or '0', 0) == 0: tables.append(tn)
                        take += 1; continue
                    if re.search(r'\b[A-Za-z_]\w*\(', re.sub(r'\((?:const )?[\w ]+\*?\)', '', rhs)): break   # a call: not a plain store
                    take += 1; continue
                if re.match(r'^swv\w+_Construct\w*\((?:\(uint8 \*\))?\(?%s(?: \+ (?:0x[0-9a-f]+|\d+))?\)?(?:,[^;]*)?\);' % q, s1): take += 1; continue
                if s1.startswith('swv_vec_ctor(') and re.search(r'\b%s\b' % q, s1): take += 1; continue
                if s1.startswith('for (') and all(re.match(r'^%s\[[^\]]+\] = [^;(]*;$' % q, x.strip()) for x in s1.split('\n')[1:] if x.strip() not in ('}', '')): take += 1; continue
                break
            if take == 0 or not tables: continue
            t = TABLES.get(tables[-1])
            if t is not None and t.primary: t = t.primary
            cls = t.cls if t is not None else None
            if cls is None or cls == 'RootObject': warn('inline ctor: no class for', tables[-1], 'in', f.name); continue
            if cls not in SYNTH_CTORS and any(n.startswith('swv%s_Construct' % cls) for n in FUNCS): warn('inline ctor: class has a constructor', cls, f.name); continue
            taken = stmts[:take]; rest = stmts[take:]
            norm = '\n'.join(re.sub(r'\b%s\b' % q, 'V', x.strip()) for x in taken)
            idents = set(re.findall(r'\b[A-Za-z_]\w*\b', '\n'.join(taken)))
            extras = [(pt, pn) for pt, pn in f.params if pn in idents]
            name = 'swv%s_Construct' % cls
            if cls in SYNTH_CTORS:
                if SYNTH_CTORS[cls][1] != norm: warn('inline ctor differs', cls, f.name); continue
            else:
                locs = dict((mm.group(2), re.sub(r'\s*\*', ' *', mm.group(1))) for mm in loc_re.finditer(f.body))
                decls = ['  %s %s;' % (locs[n], n) if not locs[n].endswith('*') else '  %s%s;' % (locs[n], n) for n in sorted(idents) if n in locs and n != v and n not in dict(f.params) and locs[n].split()[0] not in ('return', 'else')]
                me = v if vt == 'uint8 *' else 'me'
                lines = ['{']
                if me != v: lines.append('  %s%s = (%s)%s;' % (vt if vt.endswith('*') else vt + ' ', v, vt, me))
                lines += decls
                lines += ['  ' + x.strip('\n')[len(ind2):] if x.startswith(ind2) else '  ' + x.strip() for x in taken]
                lines.append('}')
                body = '\n'.join(l.replace(ind2, '  ', 1) if l.startswith(ind2) else l for l in lines) + '\n'
                body = re.sub(r'^' + re.escape(ind2), '  ', body, flags=re.M)
                params = [('uint8 *', me)] + extras
                banner = f.banner.replace(f.name, name, 1)
                comment = ('/* The constructor of %s: inlined by the compiler into %s (0x%08X), the %s bytes it allocates;\n'
                           '   written out here as the class constructor the C++ needs (the factory calls it). */' % (cls, f.name, f.addr, size))
                g = Func(f.addr, banner, comment, 'void', name, params, body)
                g.synth = f.name
                FUNCS[name] = g; CODE[name] = code_of(body)
                PROTO[name] = dict(ret='void', params=params, addr=None, comment='')
                SYNTH_CTORS[cls] = (g, norm)
            call = '%s%s(%s%s);' % (ind2, name, v if vt == 'uint8 *' else '(uint8 *)' + v, ''.join(', ' + pn for pt, pn in extras))
            new_block = '\n'.join([call] + rest)
            f.body = f.body[:m.start(2)] + new_block + f.body[m.end(2):]
            CODE[f.name] = code_of(f.body)
_synth_ctors()

# the constructor / destructor / New of each class, by name
for f in FUNCS.values():
    p, suf = prefix_of(f.name)
    if not p: continue
    cname = p[3:]
    if cname in CLASSES:
        c = CLASSES[cname]
        if suf == 'Construct': c.ctor = f
        elif suf == 'Destroy': c.dtor = f
        elif suf == 'New': c.new = f
# the base class: the constructor's first call (another class's Construct), else the destructor's base call, else the
# table's slot-1 reader / slot-0 family
def ctor_base(f):
    m = re.search(r'\b(swv\w+)_Construct\(', CODE[f.name])
    return prefix_of(m.group(1) + '_x')[0][3:] if m and m.group(1)[3:] in CLASSES and m.group(1)[3:] != f.cls else None
for c in CLASSES.values():
    base = None
    if c.ctor:
        for m in re.finditer(r'\b(swv\w+)_Construct\((\w+)\)', CODE[c.ctor.name]):
            if m.group(2) == c.ctor.params[0][1] and m.group(1)[3:] in CLASSES and m.group(1)[3:] != c.name: base = m.group(1)[3:]; break
    if base is None and c.new:
        for m in re.finditer(r'\b(swv\w+)_Construct\(\(uint8 \*\)(\w+)\)|\b(swv\w+)_Construct\((\w+)\)', CODE[c.new.name]):
            n = (m.group(1) or m.group(3))[3:]
            if n in CLASSES and n != c.name: base = n; break
    if base is None and c.dtor:
        for m in re.finditer(r'\b(swv\w+)_Destroy\((\w+),0\)', CODE[c.dtor.name]):
            if m.group(2) == c.dtor.params[0][1] and m.group(1)[3:] in CLASSES and m.group(1)[3:] != c.name: base = m.group(1)[3:]; break
    if base is None and c.table and c.table.slots:
        s = [x[1] for x in c.table.slots]
        if len(s) > 1 and s[1] == 'swvArray_Reserve' and c.name != 'Array': base = 'Array'
    c.base = base
# RootInterface at +4: the constructor / destructor / New stores the root interface table or `vtable + 8`
for c in CLASSES.values():
    for f in (c.ctor, c.dtor, c.new):
        if f and (ROOT_IFACE in CODE[f.name] or re.search(r'\+ 8;', CODE[f.name]) and 'VTABLE_' in CODE[f.name]): c.iface = True
    if c.table and c.table.secondary: c.iface = True
# hand corrections of the tree
BASE_OVERRIDE = {'RootObject': None, 'RootInterface': None, 'Array': 'RootObject', 'Object3D': 'RootObject', 'Transform': 'RootObject',
                 'Graphics3D': 'RootObject', 'ExternalReference': 'RootObject', 'M3GHeader': 'RootObject',
                 'M3GReader': 'M3GParser', 'M3GParser': 'RootObject', 'RayIntersectionBase': 'RootObject', 'RayIntersection': 'RayIntersectionBase',
                 'Renderer': 'RootObject', 'Raster': 'RootObject', 'VertexStage': 'RootObject', 'Random': 'RootObject',
                 'AnimationTrackList': 'AnimationTrackArray', 'Matrix4': None, 'Vec3': None,
                 'AnimationTrackList': 'AnimationTrackArray', 'Matrix4': None, 'Vec3': None,
                 'AnimationTrackList': 'AnimationTrackArray', 'Matrix4': None, 'Vec3': None,
                 'Section': 'RootObject', 'SectionStored': 'Section', 'SectionZlib': 'Section', 'ByteString': 'RootObject',
                 'M3GIdentifier': 'ByteString', 'SwerveIdentifier': 'ByteString', 'FactoryTable': 'RootObject', 'M3GRecord': 'RootObject',
                 'CleanupStack': 'RootObject', 'CleanupFrame': 'RootObject', 'PickState': 'RootObject', 'RaySegmentStack': 'RootObject',
                 'AlignmentTrackerList': 'RootObject', 'AlignmentTracker': 'RootObject', 'ProceduralImageArray': 'RootObject',
                 'IndexBuffer': 'Object3D', 'TriangleStripArray': 'IndexBuffer', 'DepthImage': 'Image2D', 'ProceduralImage': 'Image2D',
                 'Material': 'Object3D', 'Background': 'Object3D', 'Light': 'Node', 'Sprite3D': 'Node', 'SkinnedMesh': 'Mesh',
                 'World': 'Group', 'Loader': 'M3GReader'}
for k, v in BASE_OVERRIDE.items():
    if k in CLASSES: CLASSES[k].base = v
def ancestors(cname):
    out = []; c = CLASSES[cname]
    while c.base: out.append(c.base); c = CLASSES[c.base]
    return out
for c in CLASSES.values():
    if c.table and c.table.secondary: c.iface = True
for c in CLASSES.values():
    if any(CLASSES[a].iface for a in ancestors(c.name)): c.iface = False   # inherited through a base
CLASSES['RootInterface'].iface = False

# sizes: swv_New*(size) right before the class's constructor or table store; swvX_Clone's allocation; by hand
for f in FUNCS.values():
    code = CODE[f.name]
    for m in re.finditer(r'(\w+) = (?:\([\w \*]+\))?swv_New(?:_2|Array)?\((0x[0-9a-f]+|\d+)\);(.*?)(?=\n  \w+ = (?:\([\w \*]+\))?swv_New|\Z)', code, re.S):
        var, size, after = m.group(1), int(m.group(2), 0), m.group(3)
        cm = re.search(r'\b(swv\w+)_Construct\((?:\(uint8 \*\))?%s\)' % var, after)
        tm = re.findall(r'%s(?:\[[01]\]| \+ 4\)|\))? = \(uint32\)(VTABLE_[0-9A-F]+)' % var, after) or re.findall(r'\*\(uint32 \*\)%s = \(uint32\)(VTABLE_[0-9A-F]+)' % var, after)
        cls = None
        if tm:
            last = tm[-1]
            t = TABLES.get(last)
            if t is not None and t.primary: t = t.primary
            if t is not None and t.cls: cls = t.cls
        if cls is None and cm and cm.group(1)[3:] in CLASSES: cls = cm.group(1)[3:]
        if cls: CLASSES[cls].sizes[size] += 1
for f in FUNCS.values():   # a cfront-style self-allocating constructor: `if (x == NULL) return helper_malloc(size)` is the class size
    m = re.match(r'swv(\w+)_Construct$', f.name)
    if not m or m.group(1) not in CLASSES: continue
    am = re.search(r'if \(\w+ == NULL\)\s*return \((?:uint8|void) \*\)helper_malloc\w*\((0x[0-9a-f]+|\d+)\);', CODE[f.name])
    if am: CLASSES[m.group(1)].sizes[int(am.group(1), 0)] += 1
for f in FUNCS.values():   # an array's Allocate: swv_vec_new(..., capacity, stride, ...) is its element class's size
    m = re.match(r'swv(\w+)Array_Allocate$', f.name)
    if not m or m.group(1) not in CLASSES: continue
    am = re.search(r'swv_vec_new\([^;]*?,capacity,(0x[0-9a-f]+|\d+),', CODE[f.name])
    if am and not CLASSES[m.group(1)].sizes: CLASSES[m.group(1)].sizes[int(am.group(1), 0)] += 1
SIZE_OVERRIDE = {'M3GParser': 0x70, 'ClipVertex': 0x44, 'RaySegment': 0x18, 'RaySegmentStack': 0x14, 'RootObject': 4, 'RootInterface': 8, 'Object3D': 0x1c, 'Array': 0x10, 'Mesh': 0xac,
                 'Image2D': 0x48, 'IndexBuffer': 0x1c, 'Section': 0x8, 'M3GReader': None, 'Transformable': 0x24, 'Node': 0x88,
                 'ProceduralImageArray': 0x18, 'Random': 0xc, 'NodeAlignment': 0x10, 'EngineState': 0x3c}
for c in CLASSES.values():
    if c.name in SIZE_OVERRIDE: c.size = SIZE_OVERRIDE[c.name]
    if (c.iface or any(CLASSES[a].iface for a in ancestors(c.name))) and c.size is not None and c.size < 0xc: c.size = 0xc
    elif c.sizes: c.size = c.sizes.most_common(1)[0][0]


# ---------------------------------------------------------------- names: C prefixes -> C++ classes
RENAME_CLASS = {'M3GReader': 'Loader'}   # the native class of the JSR-184 Loader (type 28); swvLoader_* are its BREW wrappers
for old, new in RENAME_CLASS.items():
    c = CLASSES.pop(old); c.name = new; CLASSES[new] = c
    for d in CLASSES.values():
        if d.base == old: d.base = new
    for t in TABLES.values():
        if t.cls == old: t.cls = new
    CLASS_TABLE[new] = CLASS_TABLE.pop(old)
TABLE_OF_CLASS = {c: t.name for c, t in CLASS_TABLE.items()}
# C prefix -> class (the default is the prefix less `swv`)
PREFIX_CLASS = {'swvM3GReader': 'Loader', 'swvLoader': 'Loader', 'swvSkin': 'SkinnedMesh', 'swvExt': 'ExtObject', 'swvArchive': 'ExtObject',
                'swvArchiveEntry': 'ExtObject', 'swvM3G': 'M3GRecord', 'swvPick': 'Picker'}
for c in ('ExtObject',): get_class(c)
CLASSES['ExtObject'].struct = 'SwvExtObject'; CLASSES['KeyframeSequence'].struct = 'SwvKeyframeSequence'
CLASSES['Inflater'].struct = 'SwvInflater'; CLASSES['SkinBoneSet'].struct = 'SwvSkinBoneSet'
# prefixes that are not classes: free functions (namespace swv)
FREE_PREFIXES = set(['swvObj', 'swvFactory', 'swvPng', 'swvColour', 'swvQuaternion', 'swvFixedMatrix', 'swvFixedVector', 'swvSink'])
for p in FREE_PREFIXES:
    CLASSES.pop(p[3:], None)
for n in ('M3G', 'Obj', 'Factory', 'Png', 'Colour', 'Quaternion', 'FixedMatrix', 'FixedVector', 'Sink', 'Pick', 'Ext', 'Archive', 'ArchiveEntry',
          'Skin', 'Alignment', 'LightEntry'):
    CLASSES.pop(n, None)
def class_of_prefix(p):
    if p in PREFIX_CLASS: return PREFIX_CLASS[p]
    if p in FREE_PREFIXES or p is None: return None
    return p[3:] if p[3:] in CLASSES else None
# functions whose class is not their prefix's
FORCE_CLASS = {'swvObject3D_InsertAnimationTrack': ('AnimationTrackList', 0), 'swvSkin_CopyBoneSet': ('SkinBoneSet', 0), 'swvSkin_AppendBoneSet': ('SkinBoneSetArray', 0), 'swvSkin_BoneSetAt': ('SkinBoneSetArray', 0),
               'swvAlignment_Register': ('Node', 0), 'swvAlignment_Unregister': ('Node', 0), 'swvAlignment_ReferenceDestroyed': ('Node', 0),
               'swvAlignment_RemoveTracker': ('AlignmentTrackerArray', 0), 'swvAlignment_RegisterReference': ('AlignmentTrackerList', 0),
               'swvAlignment_Trackers': ('AlignmentTrackerList', None), 'swvLightEntry_MatchScale': ('RendererLight', 0),
               'swvLightEntry_Set': ('RendererLight', 0), 'swvProceduralImageArray_CopyFrom': ('ProceduralImageArray', 0),
               'swvProceduralImageArray_Evaluate': ('ProceduralImageArray', 0), 'swvProceduralImageArray_EvaluateClamped': ('ProceduralImageArray', 0),
               'swvProceduralImage_ConstructArray': ('ProceduralImageArray', 0), 'swvProceduralImage_DestroyArray': ('ProceduralImageArray', 0),
               'swv_Matrix4Construct': ('Matrix4', 0), 'swv_Matrix4Destroy': ('Matrix4', 0),
               'swvRootTable_Destroy': ('RootObject', 0), 'swvRootInterface_Destroy': ('RootInterface', 0), 'swvObject3D_GetType': ('RootInterface', 0), 'swvRandom_Hash': ('ProceduralImage', 0),
               'swvCleanupHolder_Destroy_2': ('CleanupHolder', 0), 'swvCleanupHolder_Destroy_3': ('CleanupHolder', 0),
               'swvCleanupHolder_Destroy_4': ('CleanupHolder', 0), 'swvCleanupHolder_Destroy_5': ('CleanupHolder', 0),
               'swvCleanupHolder_Destroy_6': ('CleanupHolder', 0), 'swvCleanupHolder_Destroy_7': ('CleanupHolder', 0),
               'swvCleanupHolder_Release_2': ('CleanupHolder', 0), 'swvCleanupHolder_Release_3': ('CleanupHolder', 0),
               'swvCleanupHolder_Release_4': ('CleanupHolder', 0), 'swvCleanupFrame_Destroy_2': ('CleanupFrame', 0),
               'swvM3G_ReadObject3D': ('Object3D', 0), 'thunk_swvM3G_ReadObject3D': ('Object3D', 0),
               'swvLight_Shade': ('RendererLight', 0), 'swv_SetupFlatDither': ('Raster', 0), 'swv_RasterClippedSpan': ('Raster', 0),
               'swvLight_DirectionalTerm': ('RendererLight', None), 'swvLight_OmniTerm': ('RendererLight', None), 'swvLight_SpotTerm': ('RendererLight', None),
               'swvRenderer_MakeClipVertex': ('Renderer', None), 'swvRenderer_InterpolateClipVertex': ('ClipVertex', 0),
               'swv_RasterQuadBlit': ('Raster', 0), 'swv_RasterQuad': ('Raster', 0), 'swv_RasterTriangle': ('Raster', 0),
               'swv_RasterTriangleSetup': ('Raster', 0), 'swv_FillRect': ('Raster', 0), 'swv_RasterTriangleGradients': ('Raster', 0)}
# the compiler's run-time and library, dropped from the C++ tree (listed in cpp/README.md with their addresses)
RUNTIME = set('''rt_pvfn rt_memclr_w helper_free_thunk_1 helper_free_thunk_2 helper_free_thunk_3 helper_malloc_thunk_1 helper_malloc_thunk_2
swv_New swv_New_2 swv_NewArray helper_malloc helper_free thunk_swv_memset thunk_swv_memcpy swv_memset swv_memcpy swv_memcpy_word_aligned
swv_memcmp swv_f2d swv_fadd swv_frsb swv_fsub swv_frdiv swv_fdiv swv_fcmp_a swv_ffix swv_ffltu swv_fflt swv_fcmp_b swv_fcmp_c swv_fmul
swv_fp_status swv_vec_ctor swv_vec_dtor swv_vec_new swv_vec_delete double_to_float_checked set_errno rt_stack_postlongjmp rt_memset
rt_memcpy float_raise_exception raise_signal_and_exit raise_signal semihosting_exit debug_write_char swv_d2f swv_dadd swv_drsb swv_dsub
swv_drdiv swv_ddiv swv_ddiv_mantissas swv_dcmp_a swv_dfix swv_dflt swv_dcmp_b swv_dcmp_c swv_dmul swv_drem swv_dsqrt swv_rt_div0
swv_rt_sdiv swv_rt_udiv swv_GetErrnoPtr swv_GetFpStatusPtr swv_abs default_signal_handler c_raise rt_div0_raise
thunk_adler32 thunk_swvInflater_Close thunk_swvRenderer_New thunk_swv_InitVtbl_Object3D thunk_swvTexture2D_SetImageValue
thunk_swvTransform_SetValue thunk_swvM3G_ReadObject3D swv_GetGlobal00_thunk swv_SetGlobal00_thunk ll_mul ll_mul_int ll_sdiv ll_udiv'''.split())
RUNTIME = set(n for n in RUNTIME if n in FUNCS)
# a second copy of a function the compiler emitted (the same body but for a helper table entry): one C++ function
DUPLICATES = {'swvCleanupFrame_Destroy_2': ('swvCleanupFrame_Destroy', 'slot 0 of the cleanup frame table 0x01002558')}
for dup, (kept, where) in DUPLICATES.items():
    if dup in FUNCS and kept in FUNCS:
        import textwrap
        note = '0x%08X %s (%s) is the compiler\'s second copy of this function, the same body but for its helper table entry: the one C++ function stands for both.' % (FUNCS[dup].addr, dup, where)
        FUNCS[kept].comment = (FUNCS[kept].comment.rstrip() + '\n' if FUNCS[kept].comment.strip() else '') + '/* ' + textwrap.fill(note, 104, subsequent_indent='   ')[3:] + ' */'
MATH = set(n for n in FUNCS if n.startswith('math_')) | set(['swv_expf'])
MATH = set(n for n in MATH if n in FUNCS)
GLUE = set(n for n in FUNCS if n.startswith('AEE') or n.startswith('ISwerve_') or n in ('swv_NewSwerve', 'swv_FreeAppData', 'swv_CloseApplet',
           'swv_EngineStartup', 'swv_EngineShutdown', 'swv_GetGlobals', 'swv_GetGlobal00', 'swv_SetGlobal00', 'swv_GetSwerveObject',
           'swv_GetVtblCache', 'swv_SetSectionWriteBack', 'swv_RestoreSectionCaching', 'swv_setjmp', 'swv_longjmp', 'swv_WrapObject', 'swv_NativeRelease') or
           n.startswith('swv_Create_') or n.startswith('swv_InitVtbl_') or n.startswith('swvObj_') or n in ('IGraphics3D_BindTarget', 'swv_Graphics3D_bindTarget',
           'swv_Graphics3D_New', 'helper_GetAppInstance'))
CPP_KEYWORDS = set('new delete class this throw try catch template typename namespace operator using virtual explicit export friend inline mutable private protected public bool true false and or not xor asm register union struct enum default case switch int char float double void auto static const volatile signed unsigned short long return goto if else for while do break continue sizeof typedef extern'.split())

def uses_as_object(f, p):
    """does the body treat parameter p as an object (fields at offsets, its table, passed to engine functions)?"""
    code = re.sub(r'/\*.*?\*/', '', f.body, flags=re.S); q = re.escape(p)
    t = dict((n_, t_) for t_, n_ in f.params).get(p, '')
    idx = r'|\b%s\[\w' % q if 'uint8' not in t else ''
    return bool(re.search(r'\(%s \+ |\b%s \+ 4\b|\*\((?:const )?u?int32 \*\)%s\b|\bswv\w*\((?:[^()]*,)? ?(?:\([\w \*]+\))?%s\b|\(\w+ \*\*?\)%s\b%s' % (q, q, q, q, q, idx), code))
VIRTUAL_TARGETS = None
def is_virtual_name(n):
    global VIRTUAL_TARGETS
    if VIRTUAL_TARGETS is None:
        VIRTUAL_TARGETS = set()
        for t in TABLES.values():
            for part in (t, t.secondary):
                if part is None: continue
                for sl in (part.slots if hasattr(part, 'slots') else part): VIRTUAL_TARGETS.add(sl[1] if isinstance(sl, tuple) else sl)
    return n in VIRTUAL_TARGETS
def method_name(suffix):
    n = camel(suffix) if '_' in suffix else suffix[0].lower() + suffix[1:]
    n = re.sub(r'_(\d)$', r'\1', n)
    if n in CPP_KEYWORDS: n += '_'
    return n

# ---------------------------------------------------------------- classify the functions
STATELESS = set(['Picker', 'EmptyObject'])   # no data: their methods are static, their constructors nothing
SELF_TYPES = ('uint8 *', 'const uint8 *', 'uint32 *', 'const uint32 *', 'int32 *', 'const int32 *', 'uint8 **', 'int *', 'uint *')
SLOT0_FUNCS = set(c.table.slots[0][1] for c in CLASSES.values() if c.table and c.table.slots and c.table.slots[0][0] == 0)   # a class's slot 0 is its destructor
for f in FUNCS.values():
    if f.name in RUNTIME: f.kind = 'drop'; continue
    if f.name in DUPLICATES: f.kind = 'drop'; continue   # the compiler's second copy of another function
    if f.name.startswith('swvCleanupHolder_'): f.kind = 'drop'; f.template = 'CleanupHolder'; continue   # template instances (hand/cleanup_holder.hpp)
    if f.name in MATH: f.kind = 'math'; continue
    if f.name in GLUE: f.kind = 'glue'; continue
    p, suf = prefix_of(f.name)
    cls = None; si = 0
    if f.name in FORCE_CLASS: cls, si = FORCE_CLASS[f.name]
    elif p: cls = class_of_prefix(p)
    if cls is None: f.kind = 'free'; continue
    if suf is None:   # swv_Matrix4Construct: no class prefix
        suf = re.sub(r'^swv_?', '', f.name)
        if suf.startswith(cls): suf = suf[len(cls):]
    f.cls = cls; c = CLASSES[cls]
    first = f.params[0] if f.params else None
    if cls in STATELESS:
        if suf.startswith('Construct') or suf.startswith('Destroy'): f.kind = 'drop'; continue
        if first and first[0] in SELF_TYPES: f.drop_idx.add(0)
        f.kind = 'static'; f.method = method_name(suf); f.self_index = None; c.methods.append(f); continue
    def is_self(t, cls):
        st = CLASSES[cls].struct
        return t in SELF_TYPES or (st and t.replace('const ', '') == st + ' *')
    # the object: the first self-typed parameter, or the one named after the class when that is not the first
    def name_matches(n, cn):
        n = n.lower(); cn = cn.lower()
        return n == cn or (len(n) >= 4 and (cn.startswith(n) or n.startswith(cn)))
    if si == 0 and f.name not in FORCE_CLASS:
        for i_, (t_, n_) in enumerate(f.params):
            if is_self(t_, cls) and name_matches(n_, cls): si = i_; break
    if p == 'swvM3G' and suf.startswith('Read') and first and first[1] != 'stream':
        target = {'Header': 'M3GHeader'}.get(suf[4:], suf[4:])
        if target in CLASSES and is_self(first[0], target):
            f.cls = target; f.kind = 'virtual' if CLASSES[target].table else 'method'; f.method = 'read'; f.self_index = 0; CLASSES[target].methods.append(f); continue
        f.kind = 'free'; f.cls = None; continue
    if first and first[0] in ('ISwerveObject *', 'IGraphics3D *', 'ISwerve *'):
        f.kind = 'wrapper'; f.method = suf; f.self_index = None
    elif cls == 'M3GRecord' and p == 'swvM3G':
        f.kind = 'method'; f.method = method_name(suf); f.self_index = 0
    elif suf == 'Construct' or (suf.startswith('Construct') and si == 0 and first and is_self(first[0], cls)):
        f.kind = 'ctor'; f.method = None
    elif (re.match(r'^Destroy(_\d+)?$', suf) or f.name in SLOT0_FUNCS) and first and is_self(first[0], cls):
        f.kind = 'dtor'; f.method = None
    elif si is None or not first or first[0] == 'void' or not is_self(first[0], cls):
        f.kind = 'static'; f.method = method_name(suf); f.self_index = None
    elif not uses_as_object(f, f.params[si][1]) and not is_virtual_name(f.name):
        f.kind = 'static'; f.method = method_name(suf); f.self_index = None
    else:
        if si == 0 and first[0] in ('uint32 *', 'const uint32 *', 'int32 *', 'const int32 *') and not c.struct:
            for i_, (t_, n_) in enumerate(f.params):   # an out-pointer first: the object is the first byte pointer after it
                if t_ in ('uint8 *', 'const uint8 *'): si = i_; break
        f.kind = 'method'; f.method = method_name(suf); f.self_index = si
        f.const = f.params[si][0].startswith('const ')
    if f.kind in ('ctor', 'dtor') and f.params and f.params[0][0].startswith('const '): f.const = False
    c.methods.append(f)
if 'CleanupHolder' in CLASSES: del CLASSES['CleanupHolder']   # a template now (hand/cleanup_holder.hpp)
# `_New` factories: static `create`
for f in FUNCS.values():
    if f.kind == 'static' and f.method == 'new_': f.method = 'create'
# the virtual slots: each class's tables name the methods; the class whose table first has a slot declares it
def strip_thunk(n): return n[6:] if n.startswith('thunk_') else n
def slot_name(target):
    """the C++ method name a table slot's target stands for"""
    t = strip_thunk(target)
    if t == 'rt_pvfn': return None
    f = FUNCS.get(t)
    if f is None: return None
    if f.kind == 'dtor': return '~'
    if f.kind == 'virtual' and f.method == 'read': return 'read'
    if f.method == 'getType' or (f.name.endswith('_GetType')): return 'getType'
    return f.method
VSLOT = {}   # (class, 'p'|'s', slot offset) -> method name
def class_slots(c):
    out = []
    if not c.table: return out
    for o, tg, th, sub in c.table.slots: out.append(('p', o, tg))
    if c.table.secondary:
        for o, tg, th, sub in c.table.secondary.slots: out.append(('s', o, tg))
    return out
def derived_of(cname): return [d for d in CLASSES.values() if d.base == cname]
def resolve_slot_name(c, which, off):
    """the method of a slot, from this class's target or a derived class's when it is pure"""
    for w, o, tg in class_slots(c):
        if w == which and o == off:
            n = slot_name(tg)
            if n: return n
    for d in derived_of(c.name):
        n = resolve_slot_name(d, which, off)
        if n: return n
    return None
def topo_classes():
    """the classes, bases and member objects' classes first"""
    out = []; seen = set(); members = globals().get('MEMBERS') or {}; lay = globals().get('LAYOUT') or {}
    def visit(c):
        if c.name in seen: return
        seen.add(c.name)
        if c.base: visit(CLASSES[c.base])
        if c.iface and 'RootInterface' in CLASSES: visit(CLASSES['RootInterface'])
        for mc, n in members.get(c.name, {}).values():
            if mc in CLASSES: visit(CLASSES[mc])
        for fi in lay.get(c.name, {}).values():
            if fi.member in CLASSES: visit(CLASSES[fi.member])
        out.append(c)
    for c in CLASSES.values(): visit(c)
    return out
SLOT_RENAME = {('Section', 'p', 0x8): 'dataWord', ('Image2D', 's', 0x24): 'imageType'}
HAND_METHOD = {'swvM3GRecord_ReadByte': 'nextByte'}   # C function -> C++ method name, where the automatic name collides
for n_, m_ in HAND_METHOD.items():
    if n_ in FUNCS: FUNCS[n_].method = m_
for c in topo_classes():
    for which, off, tg in class_slots(c):
        n = None
        for a in ancestors(c.name):
            if (a, which, off) in VSLOT: n = VSLOT[(a, which, off)]; break
        if n is None and which == 's' and ('RootInterface', 'p', off) in VSLOT: n = VSLOT[('RootInterface', 'p', off)]
        if n is None: n = SLOT_RENAME.get((c.name, which, off)) or resolve_slot_name(c, which, off)
        if n is None: n = 'slot%s%02x' % (which, off); warn('unnamed slot', c.name, which, hex(off))
        VSLOT[(c.name, which, off)] = n
# which class declares each virtual: the topmost class whose table has the slot (by name)
DECLARES = {}   # (class, method) -> declaring class
for c in CLASSES.values():
    for which, off, tg in class_slots(c):
        n = VSLOT[(c.name, which, off)]
        decl = c.name
        for a in reversed(ancestors(c.name) + (['RootInterface'] if CLASSES[c.name].iface or any(CLASSES[x].iface for x in ancestors(c.name)) else [])):
            if any(k[0] == a and v == n for k, v in VSLOT.items()): decl = a; break
        DECLARES[(c.name, n)] = decl
# mark the functions the slots name as virtual (overrides) and record each class's own virtual declarations
VIRTUAL_DECL = collections.defaultdict(collections.OrderedDict)   # class -> method -> Func (the implementation in that class, or None if pure)
for c in CLASSES.values():
    for which, off, tg in class_slots(c):
        n = VSLOT[(c.name, which, off)]
        if n == '~': continue
        f = FUNCS.get(strip_thunk(tg))
        decl = DECLARES[(c.name, n)]
        if f is not None and f.kind in ('method', 'virtual', 'static') and f.cls == c.name:
            f.kind = 'virtual'; f.method = n
        if decl == c.name and n not in VIRTUAL_DECL[c.name]:
            VIRTUAL_DECL[c.name][n] = f if (f is not None and f.cls == c.name) else None
        elif f is not None and f.cls == c.name and n not in VIRTUAL_DECL[c.name]:
            VIRTUAL_DECL[c.name][n] = f   # an override of an ancestor's slot
# `setScopeValue` (the native method, the C name's suffix telling it from the BREW wrapper) -> `setScope`
for c in CLASSES.values():
    names = set(f.method for f in c.methods if f.method)
    for f in c.methods:
        if f.method and f.method.endswith('Value') and len(f.method) > 5 and f.method[:-5] not in names: f.method = f.method[:-5]
for key, n in list(VSLOT.items()):
    if n.endswith('Value') and len(n) > 5:
        cn = key[0]
        if not any(f.method == n[:-5] and f.kind != 'virtual' for f in CLASSES[cn].methods): VSLOT[key] = n[:-5]
for cn, d in list(VIRTUAL_DECL.items()):
    VIRTUAL_DECL[cn] = collections.OrderedDict(((n[:-5] if n.endswith('Value') and len(n) > 5 and (n[:-5] in [VSLOT[k] for k in VSLOT if k[0] == cn]) else n), f) for n, f in d.items())
for key, decl in list(DECLARES.items()):
    n = key[1]
    if n.endswith('Value') and len(n) > 5 and (n[:-5] in [VSLOT[k] for k in VSLOT if k[0] == key[0]]): DECLARES[(key[0], n[:-5])] = decl
# `setScopeValue` (the native method, the C name's suffix telling it from the BREW wrapper) -> `setScope`
for c in CLASSES.values():
    names = set(f.method for f in c.methods if f.method)
    for f in c.methods:
        if f.method and f.method.endswith('Value') and len(f.method) > 5 and f.method[:-5] not in names: f.method = f.method[:-5]
for key, n in list(VSLOT.items()):
    if n.endswith('Value') and len(n) > 5:
        cn = key[0]
        if not any(f.method == n[:-5] and f.kind != 'virtual' for f in CLASSES[cn].methods): VSLOT[key] = n[:-5]
for cn, d in list(VIRTUAL_DECL.items()):
    VIRTUAL_DECL[cn] = collections.OrderedDict(((n[:-5] if n.endswith('Value') and len(n) > 5 and (n[:-5] in [VSLOT[k] for k in VSLOT if k[0] == cn]) else n), f) for n, f in d.items())
for key, decl in list(DECLARES.items()):
    n = key[1]
    if n.endswith('Value') and len(n) > 5 and (n[:-5] in [VSLOT[k] for k in VSLOT if k[0] == key[0]]): DECLARES[(key[0], n[:-5])] = decl
for f in FUNCS.values():   # the constructor / destructor whose name does not spell the class
    if f.cls in CLASSES:
        if f.kind == 'ctor' and CLASSES[f.cls].ctor is None: CLASSES[f.cls].ctor = f
        if f.kind == 'dtor' and CLASSES[f.cls].dtor is None: CLASSES[f.cls].dtor = f
# every class with a table has a virtual destructor; a `_GetType` is the getType override
for f in FUNCS.values():
    if f.cls and f.name.endswith('_GetType') and f.kind in ('method', 'static'): f.kind = 'virtual'; f.method = 'getType'; f.self_index = 0
for c in CLASSES.values():
    if c.dtor and c.table: c.dtor.kind = 'vdtor'
    if c.ctor: c.ctor.method = None

# ---------------------------------------------------------------- the free functions: namespace swv
def free_name(n):
    m = re.match(r'swv_(\w+)$', n) or re.match(r'swv([A-Z]\w*?)_(\w+)$', n)
    if n.startswith('swv_'): base = n[4:]
    else:
        p, suf = prefix_of(n); base = (p[3:] if p else '') + suf
    nm = base[0].lower() + base[1:]
    nm = re.sub(r'_(\d)$', r'\1', nm)
    if nm in CPP_KEYWORDS: nm = {'throw': 'throwError'}.get(nm, nm + '_')
    return nm
def cpp_name(f):
    if f.kind in ('method', 'virtual', 'static'): return '%s::%s' % (f.cls, f.method)
    if f.kind == 'wrapper': return 'api::%s_%s' % (f.cls, f.method)
    if f.kind == 'ctor': return '%s::%s' % (f.cls, f.cls)
    if f.kind in ('dtor', 'vdtor'): return '%s::~%s' % (f.cls, f.cls)
    if f.kind == 'math': return 'Math::' + MATH_NAMES[f.name]
    if f.kind == 'glue': return f.name
    return 'swv::' + free_name(f.name)

# ---------------------------------------------------------------- pointer variables: which class they point to
# CLASSOF[(function, variable)] = class; the self parameter, struct-typed parameters, locals assigned from a
# class's constructor / factory, variables passed as the object of a class's method.
CLASSOF = {}
SELF_FIXED = set()
RETCLASS = {}   # function -> class of the object it returns
for f in FUNCS.values():
    if f.kind in ('ctor',): RETCLASS[f.name] = f.cls
    if f.kind == 'static' and f.method == 'create': RETCLASS[f.name] = f.cls
    for t, n in f.params:
        st = re.sub(r'^const ', '', t)
        for c in CLASSES.values():
            if c.struct and st == c.struct + ' *': CLASSOF[(f.name, n)] = c.name
    if f.kind in ('method', 'virtual', 'ctor', 'dtor', 'vdtor') and f.self_index is not None and f.params:
        CLASSOF[(f.name, f.params[f.self_index][1])] = f.cls; SELF_FIXED.add((f.name, f.params[f.self_index][1]))
for f in FUNCS.values():
    mm = re.match(r'swv_(Matrix4|Vec3)\w*$', f.name)
    if mm:
        for t, n in f.params:
            if t in ('uint32 *', 'const uint32 *', 'int32 *', 'const int32 *', 'void *', 'const void *') and n not in ('values', 'out', 'result3', 'vector4', 'w'):
                vec = mm.group(1) == 'Vec3' or n in ('point', 'vector', 'translation') or (n == 'result' and 'Transform' in f.name and 'Vector4' not in f.name)
                CLASSOF[(f.name, n)] = 'Vec3' if vec else 'Matrix4'; SELF_FIXED.add((f.name, n))
        if f.ret in ('uint32 *', 'const uint32 *'): RETCLASS[f.name] = mm.group(1)
    for t, n in f.params:
        if n == 'matrix' and t in ('uint32 *', 'const uint32 *') and (f.name, n) not in CLASSOF: CLASSOF[(f.name, n)] = 'Matrix4'; SELF_FIXED.add((f.name, n))
for f in FUNCS.values():   # a getter named after a class returns one: swvMesh_AppearanceValue -> Appearance
    if f.ret in ('uint8 *', 'const uint8 *') and f.method and f.name not in RETCLASS:
        cn = f.method[0].upper() + f.method[1:]
        if cn in CLASSES and cn not in STATELESS and cn != 'Array': RETCLASS[f.name] = cn
RETCLASS['swvVertexBuffer_Array'] = 'VertexArray'
for f in FUNCS.values():
    if f.ret in ('uint32 *', 'const uint32 *') and 'Matrix' in f.name and f.name not in RETCLASS and f.name.startswith('swv') and not f.name.startswith('swv_'): RETCLASS[f.name] = 'Matrix4'
RETCLASS.update({'swvM3G_ReadObjectIndex': 'Object3D', 'swvM3G_ReadNodeReference': 'Node', 'swvGroup_Child': 'Node', 'swvFactory_New': 'Object3D',
                 'swv_AssignReference': 'Object3D', 'swvPick_Record': 'RayIntersection', 'swvPick_NewRecord': 'RayIntersection',
                 'swvAlignment_Trackers': 'AlignmentTrackerList', 'swv_CleanupStack': 'CleanupStack', 'swv_CleanupStackIfAny': 'CleanupStack',
                 'swv_ErrorFrames': 'ErrorFrames', 'swv_ErrorFramesIfAny': 'ErrorFrames', 'swv_EngineState': 'EngineState', 'swv_GetGlobal00_thunk': 'EngineState', 'swv_GetGlobal00': 'EngineState',
                 'swv_TryPush': 'ErrorFrame', 'swvRenderer_New': 'Renderer', 'thunk_swvRenderer_New': 'Renderer', 'swv_Graphics3D_New': 'Graphics3D',
                 })
def has_iface(cname):
    return cname is not None and (CLASSES[cname].iface or any(CLASSES[a].iface for a in ancestors(cname)) or cname == 'RootInterface')
def is_sub(a, b):
    """a is b or derives from b (RootInterface is a base of every class with an interface part)"""
    return a == b or b in ancestors(a) or (b == 'RootInterface' and has_iface(a))
def meet_class(a, b):
    """the common ancestor of two classes (the less derived when on one chain)"""
    if a is None: return b
    if b is None: return a
    if a == 'RootInterface' or b == 'RootInterface': return 'RootInterface' if (a == b or has_iface(a) and has_iface(b)) else None
    if is_sub(a, b): return b
    if is_sub(b, a): return a
    for x in ancestors(a):
        if is_sub(b, x): return x
    return None
ARGCLS = {}   # (function, parameter) -> the common class of the arguments its callers pass
ARGWHY = {}
SETTLED = {}  # (function, parameter) -> the class settle_params wrote into CLASSOF
BODYCLS = {}   # (function, variable) -> the class the function's own body gives it (the callers' classes kept apart)
TYPED = {}     # (function, variable) -> the join of the typed evidence (fields, factories, wrapped objects, elements)
USED = {}      # (function, variable) -> the join of the use evidence (the object of a method, a parameter hint)
def body_class(fn, pn):
    """what a function's own body says of a parameter (None when only its callers did)"""
    c = BODYCLS.get((fn, pn))
    if c is None:
        c = CLASSOF.get((fn, pn))
        if c is not None and c == SETTLED.get((fn, pn)): c = None
    return c
def param_class(fn, pn):
    """the class of a parameter: the callers' common class when it is at least what the body needs"""
    body = body_class(fn, pn); a = ARGCLS.get((fn, pn))
    if (fn, pn) in FIXED_CLASS or a is None: return CLASSOF.get((fn, pn)) if body is None else body
    if body is None: return a
    if is_sub(a, body) or is_sub(body, a): return a   # the body's more derived uses are downcasts
    return body
def join_class(a, b):
    """the more derived of two classes on one chain; the common ancestor otherwise"""
    if a is None: return b
    if b is None: return a
    if a == 'RootInterface' and has_iface(b): return b
    if b == 'RootInterface' and has_iface(a): return a
    if is_sub(a, b): return a
    if is_sub(b, a): return b
    for x in ancestors(a):
        if is_sub(b, x): return x
    return None
PTR_LOCAL = re.compile(r'^\s+(?:const )?(uint8|uint32|int32|int|uint|void) \*(\w+)(?:\s*=|;)', re.M)
def ptr_locals(f):
    """the word / byte pointer locals and parameters of f (the untyped object pointers of the listing)"""
    out = set(n for t, n in f.params if t in SELF_TYPES or t in ('void *', 'int32 *', 'uint32 *', 'const uint32 *', 'const int32 *', 'int *'))
    for m in PTR_LOCAL.finditer(f.body): out.add(m.group(2))
    for m in re.finditer(r'^\s+(?:uint32|int32|float) (\w+)\[\d+\];', f.body, re.M): out.add(m.group(1))   # word arrays: Matrix4 / Vec3 on the stack
    return out
def vt_source(code, pos, name):
    """the latest `name = *(int32 *)X;` (or `, `) before pos: (object expression, 'p' | 's')"""
    best = None
    for m in re.finditer(r'(?<![\w>.])%s = (?:\*\((?:const )?int32 \*\)|\*)([^;,]+)[;,]' % re.escape(name), code[:pos]): best = m
    if best is None: return None
    x = best.group(1).strip()
    if x.startswith('(') and x.endswith(' + 4)') and re.match(r'^\(\w+ \+ 4\)$', x): return (x[1:-5], 's')
    if 'pNative' in x: return ('(RootInterface *)' + x, 's')
    return (x, 'p')
def primary_len(cls):
    """the number of slots of the class family's own (+0) table before the RootInterface part"""
    for a in [cls] + ancestors(cls):
        t = CLASSES[a].table
        if t is not None and t.secondary is not None: return len(t.slots)
    return None
def method_func(cname, method):
    for a in [cname] + ancestors(cname):
        for g in CLASSES[a].methods:
            if g.method == method and g.kind in ('method', 'virtual'): return g
    return None
def settle_params():
    for (fn, pn), a in ARGCLS.items():
        c = param_class(fn, pn)
        if c is not None: CLASSOF[(fn, pn)] = c; SETTLED[(fn, pn)] = c
MEMBERS = collections.defaultdict(dict)   # class -> offset -> (member class, count)
ELEM_CLASS = {'M3GObjectTable': 'Object3D', 'AnimationTrackList': 'AnimationTrack', 'CleanupObjectArray': 'RootObject', 'LightArray': 'Light'}
def elem_class(arr):
    """the class of an array class's items (by its name: XArray holds X pointers), None for arrays of words / structs"""
    if arr in ELEM_CLASS: return ELEM_CLASS[arr]
    for suf in ('Array', 'Table', 'List', 'Stack'):
        if arr.endswith(suf) and arr[:-len(suf)] in CLASSES and (CLASSES[arr[:-len(suf)]].table or CLASSES[arr[:-len(suf)]].base): return arr[:-len(suf)]
    return None
WHY = {}       # (function, variable) -> the rules that classed it (--why)
SURE = set()   # (function, variable) whose class is certain (a constructor, factory, wrapped object, known field, the object of a method)
NAME_CLASS = {   # a wrapped object's local / parameter name -> its JSR-184 class (the BREW API's parameter types)
    'vertexarray': 'VertexArray', 'indexbuffer': 'IndexBuffer', 'vertexbuffer': 'VertexBuffer',
    'fog': 'Fog', 'material': 'Material', 'texture': 'Texture2D', 'image': 'Image2D', 'child': 'Node', 'node': 'Node', 'camera': 'Camera',
    'light': 'Light', 'appearance': 'Appearance', 'background': 'Background', 'mesh': 'Mesh', 'group': 'Group', 'world': 'World',
    'sequence': 'KeyframeSequence', 'controller': 'AnimationController', 'track': 'AnimationTrack', 'buffer': 'VertexBuffer',
    'vertices': 'VertexBuffer', 'vertexbuffer': 'VertexBuffer', 'indices': 'IndexBuffer', 'indexbuffer': 'IndexBuffer', 'triangles': 'IndexBuffer',
    'positions': 'VertexArray', 'normals': 'VertexArray', 'colors': 'VertexArray', 'texcoords': 'VertexArray', 'array': 'VertexArray',
    'polygonmode': 'PolygonMode', 'compositingmode': 'CompositingMode', 'skeleton': 'Group', 'bone': 'Node', 'reference': 'Node',
    'zreference': 'Node', 'yreference': 'Node', 'target': 'Node', 'parent': 'Node', 'sprite': 'Sprite3D', 'transformable': 'Transformable',
    'object': 'Object3D', 'base': 'Mesh', 'activecamera': 'Camera', 'ref': 'Node', 'zref': 'Node', 'yref': 'Node',
    'ri': 'RayIntersection', 'intersection': 'RayIntersection', 'holder': 'Object3D',
}
def wrapped_class(v, pname, code):
    """the class of a wrapped object by its name, the BREW parameter's name, or the parameter it is passed to"""
    nc = NAME_CLASS.get(v.lower()) or NAME_CLASS.get(pname.lower().lstrip('p'))
    if nc: return nc
    for cm_ in re.finditer(r'\b(swv\w+)\(([^;]*)\);', code):
        g_ = FUNCS.get(cm_.group(1))
        if g_ is None or g_.kind == 'drop': continue
        for i_, a_ in enumerate(split_args(cm_.group(2))):
            if strip_casts(a_).strip() == v and i_ < len(g_.params) and CLASSOF.get((g_.name, g_.params[i_][1])): return CLASSOF[(g_.name, g_.params[i_][1])]
    return None
def infer_classes():
    changed = True; rounds = 0
    while changed and rounds < 8:
        changed = False; rounds += 1
        NEW_ARGCLS = {}; ARGWHY.clear()
        for f in FUNCS.values():
            if f.kind == 'drop': continue
            code = CODE[f.name]; names = ptr_locals(f)
            def set_cls(v, c, strong=False, sure=False, tag='', weak=False):
                """sure: typed evidence (a field's class, a factory, a wrapped object, an array element); otherwise a use
                   (the object of a method, a callee's parameter): a use never narrows a typed class (that is a downcast)"""
                nonlocal changed
                if c is None or v not in names: return
                key = (f.name, v); old = CLASSOF.get(key)
                if key in FIXED_CLASS: return
                if c == 'Vec3' and re.search(r'(?<![\w>.])%s\[(?:[3-9]|\d\d+)\]' % re.escape(v), code): return   # four or more components
                if weak and old is not None: return
                if sure:
                    if key not in SURE: SURE.add(key); changed = True
                    TYPED[key] = join_class(TYPED.get(key), c) if not strong else c
                else: USED[key] = join_class(USED.get(key), c)
                if not weak: BODYCLS[key] = TYPED.get(key) or USED.get(key)
                new = TYPED.get(key) or USED.get(key)
                if key in SETTLED and TYPED.get(key) is None and USED.get(key) is None: new = old
                if new != old and new is not None:
                    CLASSOF[key] = new; changed = True; WHY[key] = WHY.get(key, '') + ' %s:%s' % (tag, c)
            def is_sure(v): return (f.name, v) in SURE or (f.name, v) in SETTLED or (f.self_index is not None and f.params and v == f.params[f.self_index][1])
            # the object of a method call: v is of that class (or a base of it, when another call says so);
            # any other object parameter: the classes flow both ways between the argument and the parameter
            for m in re.finditer(r'\b(swv\w+)\(', code):
                g = FUNCS.get(m.group(1))
                if g is None or g.kind == 'drop': continue
                try: close = match_paren(code, m.end() - 1)
                except ValueError: continue
                args = split_args(code[m.end():close])
                for i, (pt, pn) in enumerate(g.params):
                    if i >= len(args): break
                    a = strip_casts(args[i]).strip()
                    am = re.match(r'^(\w+)$', a)
                    up = re.match(r'^\(?(\w+) \+ 4\)?$', a)
                    if up:   # `x + 4`: the RootInterface part of an object, or the address of a field
                        pc0 = param_class(g.name, pn)
                        if i == g.self_index and g.kind in ('method', 'virtual', 'dtor', 'vdtor') and has_iface(g.cls): am = up
                        elif pc0 == 'RootInterface': continue   # says only that x has an interface part
                        elif pc0 and has_iface(pc0) and (CLASSOF.get((f.name, up.group(1))) is None or has_iface(CLASSOF.get((f.name, up.group(1))))): am = up
                        else: continue
                    if not am: continue
                    if i == g.self_index and g.kind in ('method', 'virtual', 'dtor', 'vdtor', 'ctor'): set_cls(am.group(1), g.cls, sure=True, strong=(g.kind == 'ctor'), tag='object of ' + g.name); continue
                    if i == 0 and g.kind == 'static' and g.cls in STATELESS and 0 in g.drop_idx: set_cls(am.group(1), g.cls, sure=True, tag='object of ' + g.name); continue
                    if pt not in SELF_TYPES and not pt.startswith('void'): continue
                    pc = body_class(g.name, pn) if (g.name, pn) not in FIXED_CLASS else CLASSOF.get((g.name, pn)); ac = CLASSOF.get((f.name, am.group(1)))
                    if ac and is_sure(am.group(1)) and (g.name, pn) not in FIXED_CLASS and g.name not in RUNTIME and g.name not in GLUE and ac != 'RootInterface':
                        na = meet_class(NEW_ARGCLS.get((g.name, pn)), ac)
                        if na is not None: NEW_ARGCLS[(g.name, pn)] = na; ARGWHY[(g.name, pn)] = ARGWHY.get((g.name, pn), '') + ' %s:%s' % (f.name, ac)
                    if pc and am.group(1) in names: set_cls(am.group(1), pc, tag='param of ' + g.name, weak=True)
            # `v = w + 4`: the interface part of an object with one
            for m in re.finditer(r'(\w+) = (\w+) \+ (0x[0-9a-f]+|\d+);', code):
                wc = CLASSOF.get((f.name, m.group(2))); off_ = int(m.group(3), 0)
                if wc and off_ in MEMBERS.get(wc, {}) and MEMBERS[wc][off_][1] == 1: set_cls(m.group(1), MEMBERS[wc][off_][0], sure=True, strong=True, tag='member of ' + m.group(2)); continue
                if off_ != 4: continue
                if wc and has_iface(wc) and wc != 'RootInterface': set_cls(m.group(1), 'RootInterface', sure=True, strong=True, tag='interface part of ' + m.group(2))
            # the object swv_AssignReference keeps is the new one it was given
            for m in re.finditer(r'(\w+) = (?:\([\w \*]+\))?swv_AssignReference\((.*?),\s*(?:\([\w \*]+\))?(\w+)(?: != NULL \? \3 \+ 4 : NULL| \+ 4)?\);', code):
                nc = CLASSOF.get((f.name, m.group(3)))
                if nc and nc != 'RootInterface': set_cls(m.group(1), nc, sure=is_sure(m.group(3)), strong=True, tag='kept by swv_AssignReference')
            # the object a cleanup holder releases is the one it held
            for m in re.finditer(r'(\w+) = (?:\([\w \*]+\))?swvCleanupHolder_Release\w*\(&(\w+)\)', code):
                hc = CLASSOF.get((f.name, m.group(2)))
                if hc: set_cls(m.group(1), hc, sure=is_sure(m.group(2)), tag='released from ' + m.group(2))
            # the object a factory allocates and builds inline
            if f.kind == 'static' and f.method == 'create' and f.cls:
                for m in re.finditer(r'(\w+) = \([\w \*]+\)(?:swv_New\w*|helper_malloc\w*)\(', code):
                    if TYPED.get((f.name, m.group(1))) in (None, f.cls): set_cls(m.group(1), f.cls, sure=True, tag='allocated by the factory')   # unless another class's constructor runs on it
            # the result of an engine virtual call: the slot's function's return class
            for m in re.finditer(r'(\w+) = (?:\([\w \*]+\))?\(\*\(code \*\)\(\*\(int32 \*\)\(?(\w+)(?: \+ (0x[0-9a-f]+|\d+))?\)? \+ \2\)\)\((\w+)[,)]', code):
                v, vt, slot, obj = m.group(1), m.group(2), int(m.group(3) or '0', 0), m.group(4)
                oc = CLASSOF.get((f.name, obj))
                if not oc: continue
                src = vt_source(code, m.start(), vt)
                which = src[1] if src else 'p'
                if which == 'p' and has_iface(oc):
                    pl = primary_len(oc)
                    if pl is not None and slot >= 4 * pl: which, slot = 's', slot - 4 * pl
                name = VSLOT.get((oc, which, slot))
                if name == 'clone': set_cls(v, oc, sure=is_sure(obj), tag='clone of ' + obj); continue
                g = method_func(oc, name) if name else None
                if g is None and name: g = next((h for h in FUNCS.values() if h.method == name and h.cls and is_sub(oc, h.cls)), None)
                if g and g.name in RETCLASS: set_cls(v, RETCLASS[g.name], sure=True, tag='virtual ' + g.name)
            # an element of a member array / of an array object: `v = (*(T ***)(obj + off))[i]`
            for m in re.finditer(r'(\w+) = \(\*\([\w ]+\*\*\*\)\((?:\(uint8 \*\))?(\w+) \+ (0x[0-9a-f]+|\d+)\)\)\[', code):
                oc = CLASSOF.get((f.name, m.group(2)))
                if not oc: continue
                off = int(m.group(3), 0); ec = None
                if off == 4 and (oc == 'Array' or 'Array' in ancestors(oc)): ec = elem_class(oc)
                else:
                    for a in [oc] + ancestors(oc):
                        for mo, mem in MEMBERS.get(a, {}).items():
                            if off - mo == 4 and (mem[0] == 'Array' or 'Array' in ancestors(mem[0])): ec = elem_class(mem[0])
                        if ec: break
                if ec: set_cls(m.group(1), ec, sure=True, tag='element of %s' % m.group(2))
            # a local at a member object's address: `v = obj + off` / `v = (T *)(obj + off)`
            for m in re.finditer(r'(\w+) = (?:\([\w \*]+\))?\(?(\w+) \+ (0x[0-9a-f]+|\d+)\)?;', code):
                oc = CLASSOF.get((f.name, m.group(2)))
                if not oc or m.group(1) == m.group(2): continue
                off = int(m.group(3), 0)
                for a in [oc] + ancestors(oc):
                    mem = MEMBERS.get(a, {}).get(off)
                    if mem: set_cls(m.group(1), mem[0], tag='member of %s' % m.group(2)); break
            # a pointer field: `v = *(uint8 **)(obj + off)` / `*(uint8 **)(obj + off) = v`
            for m in re.finditer(r'(\w+) = \*\((?:const )?[\w]+ \*(?:const )?\*\)\((?:\((?:const )?uint8 \*\))?(\w+)(?: \+ \w+ \* 4)? \+ (0x[0-9a-f]+|\d+)(?: \+ \w+ \* 4)?\);', code):
                oc = CLASSOF.get((f.name, m.group(2)))
                if not oc: continue
                key = (owner_of_raw(oc, int(m.group(3), 0)), int(m.group(3), 0))
                vc = CLASSOF.get((f.name, m.group(1)))
                if vc and vc != 'RootInterface' and is_sure(m.group(1)) and not FIELDCLS.get(key): FIELDCLS[key] = vc; changed = True
                elif FIELDCLS.get(key): set_cls(m.group(1), FIELDCLS[key], sure=True, tag='field %s+0x%x' % key)
            for m in re.finditer(r'\*\((?:const )?[\w]+ \*(?:const )?\*\)\((?:\((?:const )?uint8 \*\))?(\w+) \+ (0x[0-9a-f]+|\d+)\) = (?:\(uint8 \*\))?(\w+);', code):
                oc = CLASSOF.get((f.name, m.group(1)))
                if not oc: continue
                key = (owner_of_raw(oc, int(m.group(2), 0)), int(m.group(2), 0))
                vc = CLASSOF.get((f.name, m.group(3)))
                if vc and vc != 'RootInterface' and is_sure(m.group(3)) and not FIELDCLS.get(key): FIELDCLS[key] = vc; changed = True
                elif FIELDCLS.get(key): set_cls(m.group(3), FIELDCLS[key], sure=True, tag='stored to %s+0x%x' % key)
            # assignment from a function with a known return class, or from another classed variable
            for m in re.finditer(r'(\w+) = (?:\([\w \*]+\))?(\w+)\(', code):
                v, fn = m.group(1), m.group(2)
                if fn in RETCLASS: set_cls(v, RETCLASS[fn], sure=True, tag='returned by ' + fn)
            for m in re.finditer(r'(?<![*\w>.\]])(\w+) = (\([\w \*]+\))?(\w+);', code):
                v, w = m.group(1), m.group(3)
                if m.group(2) and re.match(r'^\((?:const )?(?:u?int32|uint16|int16|float64|uint32 \*|int32 \*) \*\)$', m.group(2)): continue
                if (f.name, w) in CLASSOF: set_cls(v, CLASSOF[(f.name, w)], sure=is_sure(w), tag='copy of ' + w)
            # the native behind a BREW object: the wrapper's class
            if f.kind == 'wrapper':
                for m in re.finditer(r'(\w+) = (?:\([\w \*]+\))?(\w+)->pNative;', code):
                    if m.group(2) == f.params[0][1]: set_cls(m.group(1), f.cls, sure=True)
                    else:
                        nc = wrapped_class(m.group(1), m.group(2), code)
                        set_cls(m.group(1), nc or 'Object3D', sure=nc is not None)   # Object3D: a fallback, not evidence for the callees
                for m in re.finditer(r'(\w+) = \w+ != NULL \? (?:\([\w \*]+\))?(\w+)->pNative : NULL;', code):
                    if m.group(2) != f.params[0][1]:
                        nc = wrapped_class(m.group(1), m.group(2), code)
                        set_cls(m.group(1), nc or 'Object3D', sure=nc is not None)
            # the return value's class
            if f.ret in SELF_TYPES and f.name not in RETCLASS:
                for m in re.finditer(r'\breturn (?:\([\w \*]+\))?(\w+);', code):
                    c = CLASSOF.get((f.name, m.group(1)))
                    if c: RETCLASS[f.name] = c; changed = True; break
        for g in FUNCS.values():   # an unclassed object parameter named after a class (vertexArray, indexBuffer)
            if g.kind in ('drop', 'math', 'glue'): continue
            for t, n in g.params:
                if t in SELF_TYPES and t.count('*') == 1 and (g.name, n) not in CLASSOF and n.lower() in NAME_CLASS and (g.name, n) not in HAND_NOCLASS:
                    CLASSOF[(g.name, n)] = NAME_CLASS[n.lower()]; WHY[(g.name, n)] = WHY.get((g.name, n), '') + ' name:' + NAME_CLASS[n.lower()]; changed = True
        for (fn, v), c in list(CLASSOF.items()):   # a wrapped-object name on a base-classed variable: the subclass
            if c is not None and c != 'RootInterface' and (fn, v) not in FIXED_CLASS:
                nc = NAME_CLASS.get(v.lower())
                if nc and nc != c and is_sub(nc, c): CLASSOF[(fn, v)] = nc; TYPED[(fn, v)] = nc; SURE.add((fn, v)); WHY[(fn, v)] = WHY.get((fn, v), '') + ' name:' + nc; changed = True
        if NEW_ARGCLS != ARGCLS: ARGCLS.clear(); ARGCLS.update(NEW_ARGCLS); changed = True
        before = dict(CLASSOF); settle_params()
        if CLASSOF != before: changed = True
SELF_KINDS = ('method', 'virtual', 'ctor', 'dtor', 'vdtor')
FIXED_CLASS = set(SELF_FIXED)
HAND_PARAM_TYPE = dict(((fn, 'object'), 'RootObject *') for fn in ('swvCleanupStack_Pop', 'swv_CleanupPop', 'swvCleanupFrame_Pop',
                                                             'swvCleanupStack_Push', 'swvCleanupFrame_Push'))
HAND_PARAM_CLASS = {('swv_AssignReference', 'old'): 'RootInterface', ('swv_AssignReference', 'object'): 'RootInterface',
                    ('swv_NativeRelease', 'object'): 'RootInterface', ('swvLightEntry_Set', 'light'): 'Light',
                    ('swv_TryPush', 'frame'): 'ErrorFrame', ('swv_TryArm', 'frame'): 'ErrorFrame', ('swvErrorFrames_Push', 'frame'): 'ErrorFrame',
                    ('swvLight_Shade', 'light'): 'RendererLight', ('swvLight_DirectionalTerm', 'light'): 'RendererLight',
                    ('swvLight_OmniTerm', 'light'): 'RendererLight', ('swvLight_SpotTerm', 'light'): 'RendererLight',
                    ('swvProceduralImageArray_CopyFrom', 'source'): 'ProceduralImageArray', ('swvFactory_New', 'table'): 'FactoryTable',
                    ('swvSink_Write', 'sink'): 'Loader', ('swvSprite3D_CropTexCoords', 'image'): 'Image2D',
                    ('swvM3GReader_Feed', 'section'): 'Section', ('swvM3GReader_ReadRecords', 'section'): 'Section',
                    ('swvGraphics3D_BindWorld', 'worldLights'): 'LightArray', ('swvRenderer_MakeClipVertex', 'clip'): 'ClipVertex',
                    ('swvObject3D_InsertAnimationTrack', 'tracks'): 'AnimationTrackList', ('swvAlignment_Unregister', 'trackers'): 'AlignmentTrackerList',
                    ('swvAlignment_ReferenceDestroyed', 'trackers'): 'AlignmentTrackerList', ('swvLightEntry_Set', 'modelView'): 'Matrix4',
                    ('swvRenderer_RenderWorld', 'background'): 'Background', ('swvRenderer_RenderWorld', 'image'): 'Image2D',
                    ('swvSprite3D_Pick', 'appearance'): 'Appearance'}
HAND_LOCAL_RENAME = {('swvGraphics3D_BindWorld', 'lights'): 'worldLights'}   # a local that shadows a member of its class
HAND_UNCLASS = set([('swv_Matrix4Equal', 'word'), ('swv_Matrix4Equal', 'other'), ('swv_Matrix4Equal', 'matrix'), ('swv_Matrix4Scale', 'column'),
                    ('swvPicker_SegmentHitsBox', 'start'), ('swvTransform_GetValue', 'matrix'), ('swvAlignmentTracker_RemoveNode', 'nodes'),
                    ('swvTransform_SetMatrixValue', 'matrix')])   # word pointers walking an object: not the class
HAND_PARAM_TYPE[('swvTransform_GetValue', 'matrix')] = 'uint32 *'; HAND_PARAM_TYPE[('swv_Matrix4Equal', 'other')] = 'const uint32 *'
HAND_PARAM_TYPE[('swv_Matrix4Equal', 'matrix')] = 'const uint32 *'; HAND_PARAM_TYPE[('swvTransform_SetMatrixValue', 'matrix')] = 'const float *'
HAND_PARAM_TYPE[('swvRenderer_BindLights', 'lights')] = 'Light **'; HAND_PARAM_TYPE[('swvLightEntry_Set', 'modelView')] = 'const Matrix4 *'
HAND_PARAM_TYPE[('swvVertexBuffer_SetArray', 'slot')] = 'VertexArray **'
HAND_NOCLASS = set([('swvTriangleStripArray_InitExplicitValue', 'indices'), ('swvTriangleStripArray_InitExplicitValue', 'stripLengths'), ('swvRenderer_MakeClipVertex', 'texCoords'),
                    ('swvLoader_ReadFile', 'buffer'), ('swvLoader_ReadArchiveEntry', 'buffer'),
                    ('swvObject3D_GetUserParameter', 'buffer'), ('swvObject3D_GetUserParameterAt', 'buffer'),
                    ('swvObject3D_GetUserParameterValue', 'buffer'), ('swvObject3D_GetUserParameterAtValue', 'buffer')])   # parameters a class name would mislead
for hn in ('swvLoader_ReadFile', 'swvLoader_ReadArchiveEntry', 'swvObject3D_GetUserParameter', 'swvObject3D_GetUserParameterAt',
           'swvObject3D_GetUserParameterValue', 'swvObject3D_GetUserParameterAtValue'): HAND_PARAM_TYPE[(hn, 'buffer')] = 'uint8 *'
for hn in ('swv_SpanFillFlatDithered', 'swv_SpanFillGeneric', 'swv_SpanFillTexturedModulated', 'swv_SpanFillGouraud', 'swv_SpanFillTexturedGeneric',
           'swv_SpanFillGouraudAlpha', 'swv_SpanFillTexturedBlended', 'swv_SpanFillTextured'):
    HAND_PARAM_CLASS[(hn, 'raster')] = 'Raster'   # the span routines stay free: Raster.spanRoutine points at one
for (hn, hp), hc in HAND_PARAM_CLASS.items():
    if hn in FUNCS: CLASSOF[(hn, hp)] = hc; FIXED_CLASS.add((hn, hp))
for hn, hc in {'swv_AssignReference': 'RootInterface', 'swvObject3D_AnimationTrack': 'AnimationTrack', 'swvPickState_Get': 'PickState', 'swvSection_CreateStored': 'Section', 'swvSection_CreateZlib': 'Section', 'swvWorld_Lights': 'LightArray', 'swvNode_AlignmentReferenceY': 'Node', 'swvNode_AlignmentReferenceZ': 'Node'}.items():
    if hn in FUNCS: RETCLASS[hn] = hc
for f in FUNCS.values():
    if f.kind == 'drop': continue
    for m in re.finditer(r'\b(swv\w+)\(', CODE[f.name]):
        g = FUNCS.get(m.group(1))
        if g is None or g.kind == 'drop': continue
        try: close = match_paren(CODE[f.name], m.end() - 1)
        except ValueError: continue
        for i, a in enumerate(split_args(CODE[f.name][m.end():close])):
            if i >= len(g.params) or i == g.self_index and g.kind in SELF_KINDS: continue
            am = re.match(r'^\(?(?:\([\w \*]+\))?\(?(\w+) \+ 4\)?\)?$', a.strip())
            if am and g.params[i][0] in ('int *', 'uint8 *', 'void *', 'int32 *', 'uint32 *', 'const uint8 *') and (g.name, g.params[i][1]) not in CLASSOF:
                CLASSOF[(g.name, g.params[i][1])] = 'RootInterface'; FIXED_CLASS.add((g.name, g.params[i][1]))
FIELDCLS = {('World', 0x8c): 'Background', ('Sprite3D', 0x9c): 'Appearance', ('EngineState', 0x28): 'AlignmentTrackerList', ('EngineState', 0x2c): 'PickState', ('Loader', 0x10): 'Section', ('AlignmentTracker', 0x4): 'Node', ('Mesh', 0x88): 'VertexBuffer', ('RayIntersection', 0xc): 'Node', ('Transformable', 0x20): 'TransformComponents', ('Object3D', 0x10): 'AnimationTrackList', ('Object3D', 0x14): 'UserParameterArray',
            ('Node', 0x30): 'Node', ('Node', 0x34): 'Node', ('Node', 0x38): 'Node', ('Renderer', 0x4): 'Graphics3D', ('Renderer', 0x8): 'Raster',
            ('Graphics3D', 0xa8): 'Renderer', ('Graphics3D', 0xac): 'Camera', ('AnimationTrack', 0x1c): 'KeyframeSequence',
            ('AnimationTrack', 0x20): 'AnimationController', ('Appearance', 0x20): 'CompositingMode', ('Appearance', 0x24): 'Fog',
            ('Appearance', 0x28): 'PolygonMode', ('Appearance', 0x2c): 'Material', ('Appearance', 0x30): 'Texture2D', ('Appearance', 0x34): 'Texture2D',
            ('Background', 0x20): 'Image2D', ('Sprite3D', 0x98): 'Image2D', ('Texture2D', 0x2c): 'Image2D',
            ('TransformComponents', 0x28): 'Matrix4', ('Node', 0x24): 'NodeAlignment', ('NodeAlignment', 0x8): 'Node', ('NodeAlignment', 0xc): 'Node'}   # (class, offset) -> the class a pointer field points to
def owner_of_raw(cname, off):
    """the ancestor whose range (by its known size) holds off, before the layouts exist"""
    chain = [cname] + ancestors(cname)
    for i, a in enumerate(chain):
        ca = CLASSES[a]
        lo = CLASSES[ca.base].size if ca.base and CLASSES[ca.base].size is not None else 0
        if ca.size is not None and lo <= off < ca.size: return a
    return cname
infer_classes(); settle_params()
def class_of(f, v):
    return CLASSOF.get((f.name, v))

# ---------------------------------------------------------------- the fields of each class, from the raw accesses
ACCESS = collections.defaultdict(collections.Counter)   # (class, offset) -> Counter(C type)
ADDR_TAKEN = collections.defaultdict(set)                # class -> offsets whose address is taken (x + off as a value)
ADDR_MEMBER = {}                                        # (class, offset) -> Matrix4 | Vec3 (the address went to their helpers)
INNER = {}                                              # function -> {pointer local: (class, offset) it points into}
WORD_ALIAS = {}   # (function, alias) -> (variable, element size, class): `words = (uint32 *)object`
ACC_RE = re.compile(r'\*\((?:const )?([A-Za-z_]\w*(?: \*+?)?)\s?\*\)\((\w+) \+ (0x[0-9a-f]+|\d+)\)')
ACC0_RE = re.compile(r'\*\((?:const )?([A-Za-z_]\w*(?: \*+?)?)\s?\*\)(\w+)\b(?!\s*[\[(])')
IDX_RE = re.compile(r'(?<![\w>.])(\w+)\[(0x[0-9a-f]+|\d+)\]')
CASTIDX_RE = re.compile(r'\(\((?:const )?([A-Za-z_]\w*(?: \*+?)?)\s?\*\)(\w+)\)\[(0x[0-9a-f]+|\d+)\]')
def elem_size(t):
    t = t.replace('const ', '')
    if t.endswith('*'): return 4
    if t in STRUCTS and STRUCTS[t].get('size'): return STRUCTS[t]['size']   # a C struct-typed field (SwvRect)
    return SIZES.get(t, 4)
def aliases_of(f):
    out = {}
    for m in re.finditer(r'(\w+) = \((?:const )?([A-Za-z_]\w*) \*\)(\w+);', CODE[f.name]):
        if class_of(f, m.group(3)): out[m.group(1)] = (m.group(3), elem_size(m.group(2)), m.group(2))
    for m in re.finditer(r'^\s+(?:const )?([A-Za-z_]\w*) \*(\w+) = \((?:const )?[A-Za-z_]\w* \*\)(\w+);', f.body, re.M):
        if class_of(f, m.group(3)): out[m.group(2)] = (m.group(3), elem_size(m.group(1)), m.group(1))
    return out
LOCAL_TYPE_RE = re.compile(r'^\s+((?:const )?[A-Za-z_]\w*(?:\s*\*+)?)\s*\b(\w+)(?:\[[^\]]*\])?\s*(?:=|;)', re.M)
def local_types(f):
    d = {}
    for t, n in f.params: d[n] = t
    for m in LOCAL_TYPE_RE.finditer(f.body):
        if m.group(1).split()[0] not in ('return', 'goto', 'else', 'break', 'continue', 'case'): d[m.group(2)] = re.sub(r'\s*\*', ' *', m.group(1))
    for m in re.finditer(r'^\s+((?:const )?[A-Za-z_]\w*) \*(\w+)', f.body, re.M): d.setdefault(m.group(2), m.group(1) + ' *')
    for m in re.finditer(r'^\s+((?:const )?[A-Za-z_]\w*) \*const \*(\w+)', f.body, re.M): d.setdefault(m.group(2), m.group(1) + ' **')
    return d
def walking_pointer(f, n):
    """whether the listing steps the variable, or sets it from another pointer stepped by a non-literal amount"""
    b = f.body; e = re.escape(n)
    return bool(re.search(r'(?<![\w>.])%s (?:[-+]=|= %s [-+]) ' % (e, e), b) or
                re.search(r'(?<![\w>.])%s = [\w\->.]+ [-+] (?!0x[0-9a-fA-F]+\b|\d+\b)' % e, b))
def var_scale(f, v, lt=None):
    """bytes per unit of `v + n`: the pointee size of v's declared type (1 for uint8 * and unknown)"""
    t = (lt or local_types(f)).get(v)
    if t and not t.endswith('*') and re.search(r'^\s+(?:const )?%s %s\[' % (re.escape(t), re.escape(v)), f.body, re.M): return elem_size(t)   # a word array
    if not t or not t.endswith('*'): return 1
    return elem_size(t.rstrip('* ').strip()) if t.count('*') == 1 else 4
def collect_accesses():
    for f in FUNCS.values():
        if f.kind == 'drop': continue
        code = CODE[f.name]; al = aliases_of(f); lt = local_types(f)
        for k, v in al.items(): WORD_ALIAS[(f.name, k)] = v
        for m in ACC_RE.finditer(code):
            c = class_of(f, m.group(2))
            if c: ACCESS[(c, int(m.group(3), 0) * var_scale(f, m.group(2), lt))][m.group(1)] += 1
        for m in ACC0_RE.finditer(code):
            c = class_of(f, m.group(2))
            if c: ACCESS[(c, 0)][m.group(1)] += 1
        for m in IDX_RE.finditer(code):
            v, i = m.group(1), int(m.group(2), 0)
            if v in al:
                base, sz, t = al[v]; ACCESS[(class_of(f, base), i * sz)][t] += 1
            else:
                c = class_of(f, v)
                if c:
                    t = dict((n, t_) for t_, n in f.params).get(v) or local_type(f, v) or 'uint8 *'
                    et = t.replace('const ', '').rstrip('* ').strip()
                    ACCESS[(c, i * elem_size(et))][et] += 1
        for m in CASTIDX_RE.finditer(code):
            c = class_of(f, m.group(2))
            if c: ACCESS[(c, int(m.group(3), 0) * elem_size(m.group(1)))][m.group(1)] += 1
        for m in re.finditer(r'(?<![\w>.])(\w+) \+ (0x[0-9a-f]+|\d+)\b(?!\))', code):
            c = class_of(f, m.group(1))
            if c and not re.match(r'.*\*\((?:const )?[\w \*]+\)\($', code[max(0, m.start() - 40):m.start()]):
                ADDR_TAKEN[c].add(int(m.group(2), 0) * var_scale(f, m.group(1), lt))
        # `obj + off` (or a pointer set to it) handed to the matrix / vector helpers: an embedded Matrix4 / Vec3
        inner = {}   # pointer local -> (class, offset) it points into
        for m in re.finditer(r'(\w+) = (?:\([\w]+ \*\))?\(?(\w+) \+ (0x[0-9a-f]+|\d+)\)?;', code):
            if class_of(f, m.group(2)) and m.group(1) != m.group(2): inner[m.group(1)] = (class_of(f, m.group(2)), int(m.group(3), 0) * var_scale(f, m.group(2), lt))
        INNER[f.name] = inner
        for m in re.finditer(r'\b(swv_(?:Matrix4|Vec3)\w*)\(', code):
            try: close = match_paren(code, m.end() - 1)
            except ValueError: continue
            for a in split_args(code[m.end():close]):
                a = a.strip()
                am = re.match(r'^\(?(?:\([\w \*]+\))?\(?(\w+) \+ (0x[0-9a-f]+|\d+)\)?$', a)
                key = None
                if am and class_of(f, am.group(1)): key = (class_of(f, am.group(1)), int(am.group(2), 0) * var_scale(f, am.group(1), lt))
                elif re.match(r'^\w+$', a) and a in inner: key = inner[a]
                if key: ADDR_MEMBER[key] = 'Matrix4' if 'Matrix4' in m.group(1) else 'Vec3'
def local_type(f, v):
    for m in LOCAL_TYPE_RE.finditer(f.body):
        if m.group(2) == v: return m.group(1)
    return None
collect_accesses()

# embedded members: a class constructed at `this + off` in the constructor, the table stored there telling the class
def table_cls(tname):
    t = TABLES.get(tname)
    if t is None: return None
    if t.primary: t = t.primary
    return t.cls
def vtable_aliases(code):
    al = {}
    for m in re.finditer(r'(\w+) = \(uint32\)(VTABLE_[0-9A-F]+)( \+ (?:8|0x[0-9a-f]+))?;', code): al[m.group(1)] = m.group(2)
    return al
def alias_table(al, expr):
    """`vtable` or `vtable + 0x34` -> the VTABLE_ at that address"""
    m = re.match(r'^(\w+)(?: \+ (0x[0-9a-f]+|\d+))?$', expr.strip())
    if not m or m.group(1) not in al: return None
    base = al[m.group(1)]
    if not m.group(2): return base
    name = 'VTABLE_%08X' % (int(base[7:], 16) + int(m.group(2), 0))
    return name if name in TABLES else None
HAND_MEMBERS = {   # class -> {offset: (member class, count)}: member objects the detection gets wrong
    'AnimationTrackList': {0x10: ('IntArray', 1)},   # each property group's track count (swvObject3D_InsertAnimationTrack)
    'KeyframeSequence': {0x3c: ('WordArray', 1)},   # the keyframes (vtable 0x01001ED4 at +0x3c, items +0x40, count +0x44, capacity +0x48)
    'AlignmentTracker': {0x8: ('AlignmentNodeArray', 1)},   # the aligned nodes (vtable 0x010023CC at +8, swvAlignment_RegisterReference)
    'SkinBoneSet': {0x4: ('Matrix4', 1)},   # SwvSkinBoneSet.transform: 16 float bits and the flags word
    'RayIntersection': {0x28: ('Vec3', 1), 0x34: ('Vec3', 1), 0x40: ('Vec3', 1)},
    'RaySegment': {0x0: ('Vec3', 1), 0xc: ('Vec3', 1)},
    'RaySegmentStack': {0x4: ('RaySegmentArray', 1)},
    'TriangleStripArray': {0x28: ('HalfwordArray', 1), 0x38: ('HalfwordArray', 1)},
}
PLAIN_STRUCTS = set(NO_VTABLE_CLASSES) | {'RaySegment', 'ExtObject'}   # classes without a vtable word (their fields start at 0)
def find_members(c):
    f = c.ctor
    if f is None:   # no constructor: the factory (`_New` / `_Create`) builds the object inline
        f = next((g for g in c.methods if g.kind == 'static' and g.method == 'create'), None)
        if f is None:
            for (cn, off), mc in ADDR_MEMBER.items():
                if cn == c.name and off not in MEMBERS[c.name] and (c.size is None or off + CLASSES[mc].size <= c.size): MEMBERS[c.name][off] = (mc, 1)
            return
        me = next((v for v in ptr_locals(f) if re.search(r'\b%s = \([\w \*]+\)(?:helper_malloc\w*|swv_New\w*)\(' % re.escape(v), CODE[f.name])), None)
        if me is None: return
    else: me = f.params[0][1]
    code = CODE[f.name]; al = vtable_aliases(code); msc = var_scale(f, me)
    words = dict((k, v) for k, v in aliases_of(f).items() if v[0] == me)
    # explicit constructor calls on this + off
    if msc != 1: words[me] = (me, msc, 'uint32')   # a word-pointer object: its own alias
    for an, (ab, asc, at) in list(words.items()) + [(me, (me, msc, None))]:
        for m in re.finditer(r'\b(swv\w+_Construct\w*)\((?:\(uint8 \*\))?\(?%s \+ (0x[0-9a-f]+|\d+)\)?\)' % re.escape(an), code):
            mc = FUNCS.get(m.group(1))
            cls = mc.cls if mc and mc.kind == 'ctor' else None
            off = int(m.group(2), 0) * asc
            if cls: MEMBERS[c.name][off] = (cls, 1)
    def inside_member(off):
        return any(o2 <= off < o2 + (CLASSES[m2[0]].size or 4) * m2[1] for o2, m2 in MEMBERS[c.name].items())
    for (cn, off), mc in ADDR_MEMBER.items():
        if cn == c.name and not inside_member(off) and (c.size is None or off + CLASSES[mc].size <= c.size): MEMBERS[c.name][off] = (mc, 1)
    for off in list(MEMBERS[c.name]):
        if MEMBERS[c.name][off][0] in STATELESS: del MEMBERS[c.name][off]
    for off in sorted(MEMBERS[c.name]):   # a member inside another member's extent belongs to that member
        if off in MEMBERS[c.name] and any(o2 < off < o2 + (CLASSES[m2[0]].size or 4) * m2[1] for o2, m2 in MEMBERS[c.name].items() if o2 != off): del MEMBERS[c.name][off]
    for m in re.finditer(r'swv_vec_ctor\(%s \+ (0x[0-9a-f]+|\d+),%s \+ (0x[0-9a-f]+|\d+),(0x[0-9a-f]+|\d+),\(uint32\)(swv\w+)\)' % (me, me), code):
        lo, hi, step = int(m.group(1), 0), int(m.group(2), 0), int(m.group(3), 0)
        g = FUNCS.get(m.group(4)); cls = g.cls if g else None
        if cls: MEMBERS[c.name][lo] = (cls, (hi - lo) // step)
    # a table stored at this + off (the member's class table; the last store wins)
    stores = []
    for m in re.finditer(r'\*\(u?int32 \*\)\(%s \+ (0x[0-9a-f]+|\d+)\) = (?:\(uint32\)(VTABLE_[0-9A-F]+)|([^;]+));' % me, code):
        off = int(m.group(1), 0); tn = m.group(2) or alias_table(al, m.group(3))
        if tn and off != 0 and (off != 4 or not has_iface(c.name)): stores.append((off, tn))
    for wname, (base, sz, t) in words.items():
        for m in re.finditer(r'\b%s\[(\d+|0x[0-9a-f]+)\] = (?:\(uint32\)(VTABLE_[0-9A-F]+)|([^;]+));' % wname, code):
            off = int(m.group(1), 0) * sz; tn = m.group(2) or alias_table(al, m.group(3))
            if tn and off != 0 and (off != 4 or not has_iface(c.name)): stores.append((off, tn))
    last = {}
    for off, tn in stores: last[off] = tn
    for off, tn in last.items():
        cls = table_cls(tn)
        if cls and cls != 'RootObject': MEMBERS[c.name][off] = (cls, MEMBERS[c.name].get(off, (None, 1))[1])
    # a member array built with swv_vec_ctor after explicit constructions of the first elements: one array
    offs = sorted(MEMBERS[c.name])
    i = 0
    while i < len(offs) - 1:
        a, b = offs[i], offs[i + 1]
        ca, na = MEMBERS[c.name][a]; cb, nb = MEMBERS[c.name][b]
        sa = CLASSES[ca].size if ca in CLASSES else None
        if ca == cb and sa and b == a + na * sa:
            MEMBERS[c.name][a] = (ca, na + nb); del MEMBERS[c.name][b]; offs = sorted(MEMBERS[c.name]); continue
        i += 1
# sizes needed first: a class without a known size gets the end of its highest access / member
def class_end(c):
    hi = 0
    for (cn, off), cnt in ACCESS.items():
        if cn == c.name: hi = max(hi, off + max(elem_size(t) for t in cnt))
    return hi
for c in topo_classes():
    if c.size is None:
        if c.struct: c.size = STRUCTS[c.struct]['size']
        else:
            e = class_end(c); b = CLASSES[c.base].size if c.base and CLASSES[c.base].size else 0
            c.size = max(e, b, 4) if (e or b) else None
for c in topo_classes():
    if c.name in ('Matrix4', 'Vec3'): c.size = {'Matrix4': 0x44, 'Vec3': 0xc}[c.name]
    if has_iface(c.name) and c.name != 'RootInterface' and c.size is not None and c.size < 0xc: c.size = 0xc   # vptr, interface vptr, refCount
for c in topo_classes(): find_members(c)
for cn_, hm_ in HAND_MEMBERS.items():   # the hand members replace whatever the detection found over their extent
    for off in list(MEMBERS[cn_]):
        if any(ho <= off < ho + CLASSES[hm[0]].size * hm[1] for ho, hm in hm_.items()): del MEMBERS[cn_][off]
    MEMBERS[cn_].update(hm_)
# a pointer set to `obj + off` where a member lives is of the member's class: its own accesses are the member's
for fname, inner in INNER.items():
    for v, (cn, off) in inner.items():
        o = owner_of_raw(cn, off)
        if off in MEMBERS.get(o, {}) and (fname, v) not in CLASSOF: CLASSOF[(fname, v)] = MEMBERS[o][off][0]
infer_classes(); settle_params()   # again: the member objects' locals are classed now
for (fn, v), c in list(CLASSOF.items()):   # a byte pointer the listing walks over plain structs stays a byte pointer
    f = FUNCS.get(fn)
    if f is None or c not in CLASSES or CLASSES[c].table or has_iface(c) or (fn, v) in SELF_FIXED: continue
    if re.sub(r'\bconst\b|\s', '', local_types(f).get(v, '')) in ('uint8*', 'constuint8*') and walking_pointer(f, v): del CLASSOF[(fn, v)]
for f in FUNCS.values():
    for i, (t, n) in enumerate(f.params):
        if CLASSOF.get((f.name, n)) in STATELESS: f.drop_idx.add(i)
ACCESS.clear(); ADDR_TAKEN.clear(); WORD_ALIAS.clear()
collect_accesses()
for f in FUNCS.values():
    if f.kind == 'drop' or f.name in RETCLASS or not f.ret.endswith('*'): continue
    for m in re.finditer(r'\breturn (?:\([\w \*]+\))?(\w+);', CODE[f.name]):
        c = CLASSOF.get((f.name, m.group(1)))
        if c: RETCLASS[f.name] = c; break
# an object whose constructor is only ever written inline: its members from any inline construction
for c in topo_classes():
    if c.size is None:
        e = 0
        for mo, (mc, n) in MEMBERS[c.name].items(): e = max(e, mo + n * (CLASSES[mc].size or 4))
        c.size = max(e, class_end(c), 4)

# field names: by hand, then the accessors (swvX_GetY reading one word; swvX_SetYValue storing one)
FIELD_NAMES = {}
for f in FUNCS.values():
    if f.kind not in ('wrapper', 'method', 'virtual') or not f.cls: continue
    code = CODE[f.name]
    gm = re.match(r'(?:Get|Is)?(\w+?)(?:Value)?$', f.method or '')
    if f.kind == 'wrapper':
        nm = re.match(r'(?:Get|Is)(\w+)$', f.method)
        if not nm: continue
        # the native pointer (po->pNative - 4) read once at an offset, stored to the out parameter
        for m in re.finditer(r'\*\w+ = \*\((?:const )?[\w \*]+\)\((\w+) \+ (0x[0-9a-f]+|\d+)\);', code):
            c = class_of(f, m.group(1))
            if c and code.count('= *(') == 1: FIELD_NAMES.setdefault((c, int(m.group(2), 0)), nm.group(1)[0].lower() + nm.group(1)[1:])
    else:
        body = code.strip()
        nm = re.match(r'(?:get|is)?(\w+?)(?:Value)?$', f.method or '')
        if not nm or f.self_index is None or not f.params: continue
        me = f.params[f.self_index][1]
        m = re.match(r'\{\s*return \*\((?:const )?[\w \*]+\)\(%s \+ (0x[0-9a-f]+|\d+)\);\s*\}$' % me, body)
        if m and f.method.startswith(('get', 'is')): FIELD_NAMES.setdefault((f.cls, int(m.group(1), 0)), nm.group(1)[0].lower() + nm.group(1)[1:])
        m = re.match(r'\{\s*\*\((?:const )?[\w \*]+\)\(%s \+ (0x[0-9a-f]+|\d+)\) = \w+;\s*\}$' % me, body)
        if m and f.method.startswith('set'): FIELD_NAMES.setdefault((f.cls, int(m.group(1), 0)), f.method[3].lower() + f.method[4:])
HAND_FIELD_TYPE = {('VertexBuffer', 0x30): 'VertexArray *', ('EngineState', 0x30): 'RayIntersection *', ('Sprite3D', 0x9c): 'Appearance *', ('SkinBoneEntry', 0): 'Node *',
                   ('EngineState', 0x1c): 'TransformComponents *', ('EngineState', 0x20): 'Matrix4 *', ('EngineState', 0x0): 'FactoryTable *', ('EngineState', 0x18): 'int32', ('EngineState', 0x24): 'int32',
                   ('ErrorFrame', 0x0): 'uint32', ('RendererLight', 0x0): 'void (*)(RendererLight *, int32 *)', ('Array', 0xc): 'int32',
                   ('ErrorFrames', 0x0): 'ErrorFrame *', ('Raster', 0x2b8): 'void (*)(Raster *)', ('FactoryTable', 0x4): 'Object3D *(*)()',
                   ('EngineState', 0x34): 'uint32', ('EngineState', 0x38): 'int32',
                   ('VertexStageEntry', 0x0): 'int32', ('VertexStageEntry', 0x40): 'int32', ('VertexStageEntry', 0x44): 'int32', ('VertexStageEntry', 0x48): 'int32', ('VertexStageEntry', 0x4c): 'int32'}   # fields no variable access shows, or whose accesses mislead
HAND_FIELD_COUNT = {('VertexBuffer', 0x30): 2, ('Appearance', 0x30): 2, ('Appearance', 0x30): 2, ('RayIntersection', 0x18): 2, ('RayIntersection', 0x20): 2, ('ErrorFrame', 0x0): 32, ('ErrorFrames', 0x0): 5, ('FactoryTable', 0x4): 30, ('VertexStageEntry', 0x0): 16, ('VertexArray', 0x40): 3, ('VertexArray', 0x4c): 3}   # (class, offset) -> element count of a hand array field
HAND_FIELD_NAMES = {
    ('VertexBuffer', 0x30): 'texCoords', ('EngineState', 0x30): 'pickRecord', ('Transform', 0xc): 'matrix', ('AnimationTrackArray', 0x10): 'groupCounts',
    ('M3GParser', 0x48): 'm3gIdentifier', ('M3GParser', 0x54): 'swerveIdentifier',
    ('SkinBoneEntry', 0): 'bone',
    ('VertexArray', 0x40): 'componentMaximum', ('VertexArray', 0x4c): 'componentMinimum',
    ('VertexStageEntry', 0x0): 'm', ('VertexStageEntry', 0x40): 'sumShift', ('VertexStageEntry', 0x44): 'wShift', ('VertexStageEntry', 0x48): 'scaleExponent', ('VertexStageEntry', 0x4c): 'affine',   # the fixed-point matrix (swv_types.h)
    ('AlignmentTracker', 0x4): 'reference', ('Loader', 0x10): 'sectionReader', ('AnimationTrackList', 0x10): 'groupCounts',
    ('KeyframeSequence', 0x3c): 'keyframeArray', ('ErrorFrame', 0x0): 'env', ('SkinBoneSet', 0x4): 'transform', ('RendererLight', 0x0): 'shadeRoutine',
    ('RendererLight', 0x10): 'enabled', ('RendererLight', 0x80): 'backSide', ('ErrorFrames', 0x0): 'frames', ('Raster', 0x2b8): 'spanRoutine',
    ('FactoryTable', 0x4): 'creators', ('RaySegmentStack', 0x4): 'segments', ('EngineState', 0x34): 'fpStatus', ('EngineState', 0x38): 'errnoValue',
    ('Object3D', 0xc): 'userId', ('Object3D', 0x10): 'animationTracks', ('Object3D', 0x14): 'userParameters',
    ('Object3D', 0x18): 'field_18', ('Transformable', 0x1c): 'flags', ('Transformable', 0x20): 'components',
    ('Array', 0x4): 'items', ('Array', 0x8): 'count', ('Array', 0xc): 'capacity',
    ('Node', 0x24): 'alignment', ('Node', 0x2c): 'scope', ('Node', 0x30): 'parent', ('Node', 0x34): 'nextSibling', ('Node', 0x38): 'firstChild',
    ('Node', 0x28): 'alphaFactor', ('Node', 0x3d): 'nodeFlags', ('Mesh', 0x88): 'vertexBuffer', ('Mesh', 0x8c): 'indexBuffers', ('Mesh', 0x9c): 'appearances',
    ('Image2D', 0x1c): 'data', ('Image2D', 0x2c): 'paletteOffset', ('Image2D', 0x30): 'indexOffset', ('Image2D', 0x34): 'width',
    ('Image2D', 0x38): 'height', ('Image2D', 0x3c): 'alphaOffset', ('Image2D', 0x40): 'format', ('Image2D', 0x44): 'isMutable',
    ('Appearance', 0x1c): 'layer', ('Appearance', 0x20): 'compositingMode', ('Appearance', 0x24): 'fog', ('Appearance', 0x28): 'polygonMode',
    ('Appearance', 0x2c): 'material', ('Appearance', 0x30): 'texture',
    ('AnimationTrack', 0x1c): 'keyframeSequence', ('AnimationTrack', 0x20): 'controller', ('AnimationTrack', 0x24): 'targetProperty',
    ('CompositingMode', 0x1c): 'colorWrite', ('CompositingMode', 0x20): 'alphaWrite', ('CompositingMode', 0x24): 'depthTest',
    ('CompositingMode', 0x28): 'depthWrite', ('CompositingMode', 0x2c): 'blending', ('CompositingMode', 0x30): 'alphaThreshold',
    ('CompositingMode', 0x34): 'depthOffsetFactor', ('CompositingMode', 0x38): 'depthOffsetUnits',
    ('AnimationController', 0x1c): 'activeIntervalStart', ('AnimationController', 0x20): 'activeIntervalEnd', ('AnimationController', 0x24): 'referenceSequenceTime',
    ('AnimationController', 0x28): 'referenceWorldTime', ('AnimationController', 0x2c): 'speed', ('AnimationController', 0x30): 'weight',
    ('Material', 0x1c): 'ambientColor', ('Material', 0x20): 'diffuseColor', ('Material', 0x24): 'emissiveColor', ('Material', 0x28): 'specularColor',
    ('Material', 0x2c): 'vertexColorTracking', ('Material', 0x30): 'shininess',
    ('Background', 0x20): 'image', ('Sprite3D', 0x98): 'image', ('Texture2D', 0x2c): 'image',
    ('Graphics3D', 0xa8): 'renderer', ('Graphics3D', 0xac): 'camera', ('Graphics3D', 0xf4): 'lights', ('Graphics3D', 0x104): 'lightTransforms',
    ('Renderer', 0x4): 'graphics3D', ('Renderer', 0x8): 'raster',
    ('ErrorFrame', 0x80): 'active', ('ErrorFrame', 0x84): 'armed', ('ErrorFrames', 0x14): 'count',
    ('M3GHeader', 0xc): 'hasExternalReferences', ('M3GHeader', 0x10): 'totalFileSize', ('M3GHeader', 0x14): 'approximateContentSize', ('M3GHeader', 0x18): 'authoringField',
    ('CleanupHolder', 0x0): 'object',
    ('RayIntersection', 0xc): 'intersected', ('RayIntersection', 0x18): 'textureS', ('RayIntersection', 0x20): 'textureT',
    ('RayIntersection', 0x28): 'normal', ('RayIntersection', 0x34): 'rayOrigin', ('RayIntersection', 0x40): 'rayDirection',
    ('TriangleStripArray', 0x20): 'implicit', ('TriangleStripArray', 0x24): 'firstIndex', ('TriangleStripArray', 0x28): 'indices',
    ('TriangleStripArray', 0x38): 'stripLengths',
    ('EngineState', 0x0): 'factoryTable', ('EngineState', 0x18): 'animationPass', ('EngineState', 0x24): 'inflateError',
    ('PickState', 0x4): 'segments', ('PickState', 0x18): 'segment', ('PickState', 0x30): 'camera',
    ('PickState', 0x34): 'intersection', ('PickState', 0x38): 'scope', ('RaySegment', 0x0): 'origin', ('RaySegment', 0xc): 'end',
}
FIELD_NAMES.update(HAND_FIELD_NAMES)
PROSE_CLASS = {'Object3D': 'Object3D', 'Transformable': 'Transformable', 'Node': 'Node', 'Camera': 'Camera', 'Fog': 'Fog', 'Light': 'Light',
               'Sprite3D': 'Sprite3D', 'Texture2D': 'Texture2D', 'Background': 'Background', 'Image2D': 'Image2D', 'Material': 'Material',
               'PolygonMode': 'PolygonMode', 'VertexArray': 'VertexArray', 'Mesh': 'Mesh', 'VertexBuffer': 'VertexBuffer',
               'KeyframeSequence': 'KeyframeSequence', 'CompositingMode': 'CompositingMode', 'Appearance': 'Appearance',
               'AnimationTrack': 'AnimationTrack', 'AnimationController': 'AnimationController', 'the M3G reader': 'Loader',
               'the software rasteriser': 'Raster', 'The engine dynamic array': 'Array', 'The engine state': 'EngineState',
               'Node alignment reference trackers': 'AlignmentTracker', "the engine's float transform matrix": 'Matrix4',
               "the renderer's clipping": 'ClipVertex', 'Error frames and the cleanup stack': 'ErrorFrames'}
PROSE = collections.defaultdict(dict)   # class -> offset -> (description, [names])
STOP = set(['in', 'of', 'or', 'the', 'a', 'an', 'its', 'for', 'to', 'at', 'from', 'by', 'with', 'as', 'when', 'while', 'that', 'which', 'it'])
def prose_name(desc):
    """'the projection type: GENERIC ...' -> projectionType; None when the text does not start with a noun phrase"""
    d = re.split(r'[:;(,]| - ', desc)[0].strip()
    d = re.sub(r"'s\b", '', d)
    words = re.findall(r"[A-Za-z][A-Za-z0-9\-]*", d)
    if not words: return None
    if words[0].lower() in ('the', 'its', 'a', 'an'): words = words[1:]
    if not words or words[0].lower() in ('set', 'made', 'cleared', 'non-zero', 'zero', 'what', 'how', 'whether', 'if', 'which', 'this', 'that', 'guess') or words[0].isupper() and len(words[0]) > 1: return None
    out = []
    for w in words:
        if w.lower() in STOP: break
        out.append(w)
        if len(out) == 3: break
    if not out: return None
    parts = []
    for w in out:
        for q in w.split('-'): parts.append(q)
    n = parts[0].lower() + ''.join(q[0].upper() + q[1:] for q in parts[1:])
    n = re.sub(r'\W', '', n)
    if not n or n[0].isdigit() or n in CPP_KEYWORDS: return None
    return n
def parse_prose(h):
    cur = None
    for block in re.findall(r'/\* ---- (.*?)\*/', h, re.S):
        head = block.split('\n', 1)[0]
        cls = None
        for k, v in PROSE_CLASS.items():
            if head.startswith(k + ',') or head.startswith(k + ' ') or head.startswith(k + '('): cls = v; break
        if not cls: continue
        lines = block.split('\n')
        i = 0
        while i < len(lines):
            m = re.match(r' \*   \+0x([0-9a-f]+)(?: \.\. \+0x([0-9a-f]+)| / \+0x([0-9a-f]+))?\s{2,}(.*)$', lines[i])
            if not m: i += 1; continue
            desc = m.group(4).strip(); i += 1
            while i < len(lines) and re.match(r' \*\s{20,}\S', lines[i]) and not re.match(r' \*\s+\+0x', lines[i]):
                desc += ' ' + lines[i].strip(' *'); i += 1
            lo = int(m.group(1), 16)
            if m.group(3):   # `+0xe4 / +0xe8  near and far`: two fields
                parts = re.split(r' and | / ', re.split(r'[:;(]', desc)[0]) if ' and ' in desc or ' / ' in desc.split('(')[0] else [desc]
                PROSE[cls][lo] = (desc, prose_name(parts[0]))
                PROSE[cls][int(m.group(3), 16)] = (desc, prose_name(parts[1]) if len(parts) > 1 else None)
            else: PROSE[cls][lo] = (desc, prose_name(desc))
parse_prose(types_h)
for cls, d in PROSE.items():
    for off, (desc, name) in d.items():
        if name and (cls, off) not in FIELD_NAMES: FIELD_NAMES[(cls, off)] = name

class FieldInfo:
    def __init__(self, off, ctype, name, member=None, count=1):
        self.off = off; self.ctype = ctype; self.name = name; self.member = member; self.count = count; self.kind = None
        self.sub = False; self.parent = None; self.comment = None
    def size(self):
        if self.member: return (CLASSES[self.member].size or 4) * self.count
        return elem_size(self.ctype) * self.count
def owner_of(cname, off):
    """the class of cname's chain whose own range holds off"""
    c = CLASSES[cname]
    chain = [cname] + ancestors(cname)
    for a in chain:
        ca = CLASSES[a]; lo = CLASSES[ca.base].size if ca.base and CLASSES[ca.base].size is not None else (0 if a in ('RootObject', 'RootInterface') or not ca.base else 0)
        if ca.base is None: lo = 0
        if ca.size is not None and lo <= off < ca.size: return a
    return cname
def pick_type(counter):
    """the C type of a field from its accesses: pointers first, then the most frequent"""
    items = sorted(counter.items(), key=lambda x: (-x[1], x[0]))
    ptrs = [t for t, n in items if t.endswith('*')]
    if ptrs and sum(n for t, n in items if t.endswith('*')) * 4 < items[0][1] and not items[0][0].endswith('*'): ptrs = []   # a rare pointer use of a word
    if ptrs:
        # a classed pointer type wins over uint8 *
        for t in ptrs:
            if t.rstrip('* ').strip() in CLASSES or t.startswith('Swv'): return t
        return ptrs[0]
    return items[0][0]
LAYOUT = {}   # class -> OrderedDict(off -> FieldInfo) of its own fields
for cn_, mem_ in MEMBERS.items():
    for off_ in sorted(mem_):
        if any(o2 < off_ < o2 + (CLASSES[m2[0]].size or 4) * m2[1] for o2, m2 in mem_.items() if o2 != off_): del mem_[off_]
def build_layouts():
    for c in topo_classes():
        if c.name in HAND_LAYOUT: continue
        own = collections.OrderedDict()
        lo = 0 if c.base is None else CLASSES[c.base].size
        if c.iface and c.base is None: lo = 4   # the RootObject vptr; the RootInterface vptr at +4 is the second base's
        if c.name in ('RootObject', 'RootInterface'):
            if c.name not in HAND_LAYOUT: LAYOUT[c.name] = own
            continue
        if c.iface or has_iface(c.name): lo = max(lo, 0xc)
        elif (c.base is None and c.name not in PLAIN_STRUCTS) or c.table: lo = max(lo, 4)
        hi = c.size if c.size is not None else lo
        members = MEMBERS.get(c.name, {})
        for off, (mc, n) in sorted(members.items()):
            if lo <= off < hi: own[off] = FieldInfo(off, None, None, mc, n)
        for (cn, off), cnt in ACCESS.items():
            if cn != c.name and not (cn in CLASSES and c.name in ancestors(cn)): continue
            if not (lo <= off < hi): continue
            inside = any(mo <= off < mo + fi.size() for mo, fi in own.items() if fi.member)
            if inside: continue
            if off in own and not own[off].member:
                own[off].ctype = pick_type(ACCESS[(c.name, off)] + cnt) if cn != c.name else own[off].ctype
                continue
            if off in own: continue
            own[off] = FieldInfo(off, pick_type(cnt), None)
            if (c.name, off) in FIELDCLS: own[off].ctype = FIELDCLS[(c.name, off)] + ' *'
        for (cn, off), t in HAND_FIELD_TYPE.items():
            if cn != c.name or not (lo <= off < hi): continue
            if off not in own: own[off] = FieldInfo(off, t, None)
            elif not own[off].member: own[off].ctype = t
        for (cn, off), n in HAND_FIELD_COUNT.items():   # hand array fields: the elements after the first fold in
            if cn != c.name: continue
            if off not in own: own[off] = FieldInfo(off, 'uint32', None)
            own[off].count = n
            for o2 in list(own):
                if off < o2 < off + own[off].size(): del own[o2]
        # an access inside another field's extent (a byte of a word): a sub-field, written through the word
        for off, fi in sorted(own.items()):
            fi.sub = False
        for off, fi in sorted(own.items()):
            for o2, f2 in list(own.items()):
                if o2 != off and off < o2 < off + fi.size() and not fi.sub: f2.sub = True; f2.parent = fi
        for off, fi in own.items():
            if (c.name, off) in FIELDCLS and not fi.member: fi.ctype = FIELDCLS[(c.name, off)] + ' *'
            if fi.name is None: fi.name = FIELD_NAMES.get((c.name, off)) or ('field_%02x' % off)
            if off in PROSE.get(c.name, {}) and not getattr(fi, 'comment', None): fi.comment = PROSE[c.name][off][0]
        seen = collections.Counter(fi.name for fi in own.values())
        for off, fi in own.items():
            if seen[fi.name] > 1: fi.name = '%s_%02x' % (fi.name, off)
            elif c.base and any(fi.name == g.name for a_ in [c.base] + ancestors(c.base) for g in LAYOUT.get(a_, {}).values()): fi.name = '%s_%02x' % (fi.name, off)
        # struct-typed classes take the struct's fields and names
        if c.struct:
            for fl in STRUCTS[c.struct]['fields']:
                if fl.offset is None or fl.offset < lo: continue
                if any(mo <= fl.offset < mo + fi.size() for mo, fi in own.items() if fi.member):   # inside a member object
                    if fl.offset in own and not getattr(own[fl.offset], 'comment', None): own[fl.offset].comment = fl.comment
                    continue
                t = fl.type
                if fl.dims: t = t + ''.join('[%s]' % d for d in fl.dims)
                own[fl.offset] = FieldInfo(fl.offset, fl.type, fl.name, None, int(fl.dims[0], 0) if fl.dims else 1)
                own[fl.offset].comment = fl.comment
            own = collections.OrderedDict(sorted(own.items()))
        LAYOUT[c.name] = collections.OrderedDict(sorted(own.items()))
HAND_LAYOUT = {   # class -> [(offset, C type, name, member class, count, float kind, comment)]
    'Matrix4': [(0x0, 'uint32', 'm', None, 16, 'f', 'the 16 elements, column major (floats)'),
                (0x40, 'uint32', 'flags', None, 1, None, 'the classification (0x20 generic; 0x3f identity; swv_Matrix4Classify)')],
    'RootInterface': [(0x4, 'int32', 'refCount', None, 1, None, 'the reference count (swv_AssignReference, swv_NativeRelease; the BREW wrapper shares it)')],
    'Vec3': [(0x0, 'uint32', 'x', None, 1, 'f', ''), (0x4, 'uint32', 'y', None, 1, 'f', ''), (0x8, 'uint32', 'z', None, 1, 'f', '')],
    'TransformComponents': [(0x0, None, 'translation', 'Vec3', 1, None, 'T (JSR-184 1.1, Transformable)'),
                            (0xc, None, 'scale', 'Vec3', 1, None, 'S'),
                            (0x18, 'uint32', 'orientation', None, 4, 'f', 'R, a quaternion x, y, z, w'),
                            (0x28, 'Matrix4 *', 'generic', None, 1, None, 'M, or NULL while not set (allocated apart)'),
                            (0x2c, None, 'composite', 'Matrix4', 1, None, 'T R S M, made again by swvTransformable_UpdateComposite')],
    'NodeAlignment': [(0x0, 'int32', 'zTarget', None, 1, None, 'the z target (swvNode_AlignmentTargetZ; NONE without a block)'),
                      (0x4, 'int32', 'yTarget', None, 1, None, 'the y target (swvNode_AlignmentTargetY)'),
                      (0x8, 'Node *', 'zReference', None, 1, None, 'the z reference (NULL: the reference given to Node.align; -1: destroyed)'),
                      (0xc, 'Node *', 'yReference', None, 1, None, 'the y reference (as for z)')],
}
CLASSES['NodeAlignment'].size = 0x10
CLASSES['TransformComponents'].size = 0x70
for cn, rows in HAND_LAYOUT.items():
    lay = collections.OrderedDict()
    for off, t, name, mem, n, k, com in rows:
        fi = FieldInfo(off, t, name, mem, n); fi.kind = k; fi.comment = com; lay[off] = fi
    LAYOUT[cn] = lay
build_layouts()
def rename_method(old, new, classes):
    """a method's C++ name, in the given classes (every class for a virtual: the slots share the name)"""
    for g in FUNCS.values():
        if g.cls in classes and g.method == old and g.kind in ('method', 'virtual', 'static'): g.method = new
    for k, v in list(VSLOT.items()):
        if v == old and k[0] in classes: VSLOT[k] = new
    for cn in classes:
        if cn in VIRTUAL_DECL and old in VIRTUAL_DECL[cn]:
            VIRTUAL_DECL[cn] = collections.OrderedDict((new if k == old else k, v) for k, v in VIRTUAL_DECL[cn].items())
        if (cn, old) in DECLARES: DECLARES[(cn, new)] = DECLARES.pop((cn, old))
for c in list(CLASSES.values()):
    fields = set(fi.name for fi in LAYOUT.get(c.name, {}).values())
    for g in list(c.methods) + [h for h in VIRTUAL_DECL.get(c.name, {}).values() if h]:
        if g.method in fields and g.kind in ('method', 'virtual', 'static'):
            new = 'get' + g.method[0].upper() + g.method[1:]
            classes = set(CLASSES) if g.kind == 'virtual' else set([c.name])
            if any(h.method == new for cn in classes for h in CLASSES[cn].methods): warn('method clashes with a field, getter taken', g.name, new); continue
            rename_method(g.method, new, classes)
def field_by_name(cname, name):
    for a in [cname] + ancestors(cname) + (['RootInterface'] if has_iface(cname) else []):
        for off, fi in LAYOUT.get(a, {}).items():
            if fi.name == name: return fi
    return None
def field_at(cname, off):
    """(owner class, FieldInfo, inner offset) for an offset of an object of class cname, descending into members"""
    if cname == 'RootInterface' or (has_iface(cname) and 4 <= off < 0xc):   # the RootInterface part at +4
        lay = LAYOUT.get('RootInterface', {}); ro = off if cname == 'RootInterface' else off - 4
        if ro in lay: return ('RootInterface', lay[ro], 0)
        return (None, None, None)
    o = owner_of(cname, off)
    lay = LAYOUT.get(o, {})
    if off in lay:
        fi = lay[off]
        if fi.member: return field_at(fi.member, 0) if False else (o, fi, 0)
        return (o, fi, 0)
    for mo, fi in lay.items():
        if fi.member and mo <= off < mo + fi.size():
            return (o, fi, off - mo)
        if not fi.member and mo < off < mo + fi.size(): return (o, fi, off - mo)
    return (None, None, None)

# ---------------------------------------------------------------- float / double type inference
FLOAT_OPS = {'swv_fadd': 2, 'swv_fsub': 2, 'swv_frsb': 2, 'swv_fmul': 2, 'swv_fdiv': 2, 'swv_frdiv': 2, 'swv_fcmp_a': 2, 'swv_fcmp_b': 2, 'swv_fcmp_c': 2}
DOUBLE_OPS = {'swv_dadd': 2, 'swv_dsub': 2, 'swv_drsb': 2, 'swv_dmul': 2, 'swv_ddiv': 2, 'swv_drdiv': 2, 'swv_dcmp_a': 2, 'swv_dcmp_b': 2, 'swv_dcmp_c': 2,
              'swv_drem': 2, 'swv_dsqrt': 1, 'math_cos': 1, 'math_sin': 1, 'math_sqrt': 1, 'math_tan': 1}
FLOAT_RESULT = set(['swv_fadd', 'swv_fsub', 'swv_frsb', 'swv_fmul', 'swv_fdiv', 'swv_frdiv', 'swv_fflt', 'swv_ffltu', 'swv_d2f', 'double_to_float_checked',
                    'swv_InvSqrt', 'swv_expf', 'swv_CheckFloat'])
DOUBLE_RESULT = set(['swv_dadd', 'swv_dsub', 'swv_drsb', 'swv_dmul', 'swv_ddiv', 'swv_drdiv', 'swv_drem', 'swv_dsqrt', 'swv_f2d', 'swv_dflt', 'math_cos',
                     'math_sin', 'math_sqrt', 'math_tan'])
FLOAT_ARG = {'swv_ffix': [0], 'swv_f2d': [0], 'swv_CheckFloat': [0], 'swv_InvSqrt': [0], 'swv_expf': [0]}
for k, v in FLOAT_OPS.items(): FLOAT_ARG[k] = list(range(v))
DOUBLE_ARG = {'swv_dfix': [0], 'swv_d2f': [0], 'double_to_float_checked': [0]}
for k, v in DOUBLE_OPS.items(): DOUBLE_ARG[k] = list(range(v))
ENT = {}   # ('var', f, n) | ('field', class, off) | ('ret', f) -> 'f' | 'd' | 'i'
for f in FUNCS.values():
    for t, n in f.params:
        if t.startswith('float64'): ENT[('var', f.name, n)] = 'd'
    if f.ret.startswith('float64'): ENT[('ret', f.name)] = 'd'
    for m in re.finditer(r'^\s+float64 (\w+)', f.body, re.M): ENT[('var', f.name, m.group(1))] = 'd'
for n in FLOAT_RESULT: ENT[('ret', n)] = 'f'
for n in DOUBLE_RESULT: ENT[('ret', n)] = 'd'
for n, idx in FLOAT_ARG.items():
    for i in idx:
        if n in PROTO and i < len(PROTO[n]['params']): ENT[('var', n, PROTO[n]['params'][i][1])] = 'f'
for n, idx in DOUBLE_ARG.items():
    for i in idx:
        if n in PROTO and i < len(PROTO[n]['params']): ENT[('var', n, PROTO[n]['params'][i][1])] = 'd'
CONST_ENT = {}
for m in re.finditer(r'#define (FLOAT_\w+) 0x', mod_h): CONST_ENT[m.group(1)] = 'f'
for m in re.finditer(r'#define (WORD_HEXADECIMAL_[0-9A-F]+) 0x[0-9A-F]+\s*/\*[^*]*\bfloat\b', mod_h): CONST_ENT[m.group(1)] = 'f'
DOUBLE_CONSTS = collections.OrderedDict()
for m in re.finditer(r'#define (\w+)_LOW_WORD\s+(0x[0-9A-Fa-f]+)u?', mod_h):
    hm = re.search(r'#define %s_HIGH_WORD\s+(0x[0-9A-Fa-f]+)u?' % m.group(1), mod_h)
    if hm: DOUBLE_CONSTS[m.group(1)] = (int(m.group(2), 16), int(hm.group(1), 16))
CONST_ENT.update((k, 'd') for k in DOUBLE_CONSTS)
# struct fields documented as floats
for c in CLASSES.values():
    for off, fi in LAYOUT.get(c.name, {}).items():
        com = getattr(fi, 'comment', None) or ''
        if fi.ctype in ('uint32',) and not fi.member and re.search(r'\(a float\)|\bfloats?\b(?!_)', com, re.I) and not re.search(r'pointer|NULL|list|array', com): ENT[('field', c.name, off)] = 'f'
        if fi.ctype in ('uint32',) and not fi.member and re.search(r'double', com, re.I): ENT[('field', c.name, off)] = 'd'
HAND_FIELD_KIND = {('RayIntersection', 0x14): 'f', ('RayIntersection', 0x18): 'f', ('RayIntersection', 0x20): 'f'}
ENT.update(dict((('field',) + k, v) for k, v in HAND_FIELD_KIND.items()))
INT_TYPES = set(['int32', 'int16', 'int8', 'uint16', 'uint8', 'char', 'boolean', 'int', 'uint', 'AECHAR', 'AEECLSID', 'uint32 **', 'int32 *', 'int16 *',
                 'uint8 *', 'char *', 'const char *', 'AECHAR *', 'const uint8 *', 'const int32 *', 'const int16 *', 'uint8 **', 'void *', 'void **'])
def field_entity(f, var, off):
    c = class_of(f, var)
    if c is None: return None
    o, fi, inner = field_at(c, off)
    if fi is None: return ('field', owner_of(c, off), off)
    if fi.member: return ('field', fi.member, inner) if inner in LAYOUT.get(fi.member, {}) else ('field', fi.member, inner)
    return ('field', o, fi.off)
def expr_entity(e, f, lt):
    e0 = e
    e = strip_casts(e)
    e = re.sub(r'\s+', '', e)
    m = re.match(r'^\*\((?:const)?([A-Za-z_]\w*(?:\*+)?)\*\)\((\w+)\+(0x[0-9a-f]+|\d+)\)$', e)
    if m: return field_entity(f, m.group(2), int(m.group(3), 0))
    m = re.match(r'^\*\((?:const)?([A-Za-z_]\w*(?:\*+)?)\*\)(\w+)$', e)
    if m: return field_entity(f, m.group(2), 0)
    m = re.match(r'^\(\((?:const)?([A-Za-z_]\w*)\*\)(\w+)\)\[(0x[0-9a-f]+|\d+)\]$', e)
    if m: return field_entity(f, m.group(2), int(m.group(3), 0) * elem_size(m.group(1)))
    m = re.match(r'^&?([A-Za-z_]\w*)((?:->\w+|\.\w+|\[[^\]]*\])*)$', e)
    if not m: return None
    base, chain = m.group(1), m.group(2)
    if base in CONST_ENT: return ('const', base)
    if not chain:
        if base not in lt and f.cls and base not in ('this', 'NULL'):
            fi = field_by_name(f.cls, base)
            if fi is not None: return ('field', owner_of(f.cls, fi.off), fi.off)
        return ('var', f.name, base)
    # obj->name, this->name, obj->member.name
    if chain.startswith('->') or chain.startswith('.'):
        parts = re.findall(r'->\w+|\.\w+|\[[^\]]*\]', chain)
        cls = class_of(f, base) if base != 'this' else f.cls
        if base in lt and cls is None:
            t = lt[base].replace('const ', '').rstrip('* ').strip()
            if t in CLASSES: cls = t
        if cls is None and base not in lt and f.cls:
            fb = field_by_name(f.cls, base)
            if fb is not None and fb.member: cls = fb.member
        fi = None
        for i, p_ in enumerate(parts):
            if p_[0] == '[': continue
            if cls is None: fi = None; break
            fi = field_by_name(cls, p_.lstrip('->.'))
            if fi is None: break
            if fi.member: cls = fi.member
            elif i < len(parts) - 1 and any(q[0] != '[' for q in parts[i + 1:]):
                t_ = fi.ctype.replace('const ', '').rstrip('* ').strip()
                if fi.ctype.endswith('*') and t_ in CLASSES: cls = t_
                else: fi = None; break
        if fi is not None and not fi.member:
            return ('field', owner_of(cls, fi.off), fi.off)
    if chain.startswith('[') and chain.count('[') == 1 and chain.endswith(']'):
        idx = chain[1:-1]
        if (f.name, base) in WORD_ALIAS and re.match(r'^(0x[0-9a-f]+|\d+)$', idx):
            v, sz, t = WORD_ALIAS[(f.name, base)]
            return field_entity(f, v, int(idx, 0) * sz)
        c = class_of(f, base)
        if c and re.match(r'^(0x[0-9a-f]+|\d+)$', idx):
            t = lt.get(base, 'uint8 *').replace('const ', '').rstrip('* ').strip()
            return field_entity(f, base, int(idx, 0) * elem_size(t))
        return ('var', f.name, base)
    # a struct-typed pointer: sequence->duration
    c = class_of(f, base)
    if c and chain.startswith('->'):
        fname = chain[2:].split('[')[0].split('.')[0].split('->')[0]
        for off, fi in LAYOUT.get(c, {}).items():
            if fi.name == fname: return ('field', c, off)
    return None
def seed_ints():
    for c in CLASSES.values():
        for off, fi in LAYOUT.get(c.name, {}).items():
            if fi.ctype in INT_TYPES and ('field', c.name, off) not in ENT: ENT[('field', c.name, off)] = 'i'
    for f in FUNCS.values():
        for t, n in f.params:
            if t in INT_TYPES and ('var', f.name, n) not in ENT: ENT[('var', f.name, n)] = 'i'
        if f.ret in INT_TYPES and ('ret', f.name) not in ENT: ENT[('ret', f.name)] = 'i'
        for n, t in local_types(f).items():
            if t in INT_TYPES and ('var', f.name, n) not in ENT: ENT[('var', f.name, n)] = 'i'
    for f in FUNCS.values():   # a word buffer storing pointers (and floats): words
        if f.kind == 'drop': continue
        lt = local_types(f)
        for m in re.finditer(r'(?<![\w>.])(\w+)\[[^\]]+\] = \((?:uint32|int32)\)\(?(\w+)', CODE[f.name]):
            v, src = m.groups()
            if lt.get(v, '').endswith('*') and lt.get(src, '').endswith('*') and ('var', f.name, v) not in ENT: ENT[('var', f.name, v)] = 'i'
    for n in list(FLOAT_ARG) + list(DOUBLE_ARG):
        if n in PROTO:
            for t, pn in PROTO[n]['params']:
                if ('var', n, pn) not in ENT: ENT[('var', n, pn)] = 'i'
            if ('ret', n) not in ENT: ENT[('ret', n)] = 'i'
    for n in RUNTIME | GLUE:
        if n in PROTO:
            for t, pn in PROTO[n]['params']:
                if ('var', n, pn) not in ENT: ENT[('var', n, pn)] = 'i'
            if ('ret', n) not in ENT: ENT[('ret', n)] = 'i'
INT_AS_FLOAT = set()
def infer():
    seed_ints()
    changed = True; rounds = 0
    while changed and rounds < 8:
        changed = False; rounds += 1
        for f in FUNCS.values():
            if f.kind == 'drop': continue
            lt = local_types(f); code = CODE[f.name]
            def typ(e):
                try: e = strip_parens(e)
                except ValueError: return None
                if re.match(r'^\(\s*(?:u?int(?:8|16|32)?|uint|boolean|char|AECHAR|int16|uint16)\s*\)', e): return None
                m = re.match(r'^(\w+)\s*\(', e)
                try: whole = m and match_paren(e, m.end() - 1) == len(e) - 1
                except ValueError: return None
                if whole:
                    k = ENT.get(('ret', m.group(1)))
                    return None if k == 'i' else k
                if re.match(r'^0x[0-9a-fA-F]+$', e) or re.match(r'^\d+$', e): return None
                en = expr_entity(e, f, lt)
                if en and en[0] == 'const': return CONST_ENT[en[1]][0]
                k = ENT.get(en) if en else None
                return None if k == 'i' else k
            def word_typed(en):
                if en[0] == 'var':
                    if (f.name, en[2]) in CLASSOF: return False
                    t = lt.get(en[2])
                    if t is None: return True
                elif en[0] == 'field':
                    fi = LAYOUT.get(en[1], {}).get(en[2])
                    if fi is None or fi.member: return fi is None
                    t = fi.ctype
                    if t.replace('const ', '').rstrip('* ').strip() in CLASSES: return False
                else: return True
                t = re.sub(r'\s+', ' ', t.replace('struct ', '').replace('const ', '')).strip()
                return t in ('uint32', 'uint32 *', 'uint32 **', 'undefined4', 'float64', 'float64 *', 'uint')
            def mark(e, k):
                nonlocal changed
                try: e = strip_parens(e)
                except ValueError: return
                if re.match(r'^\(\s*(?:u?int(?:8|16|32)?|uint|boolean|char|AECHAR|int16|uint16)\s*\)', e): return
                m = re.match(r'^(\w+)\s*\(', e)
                try: whole = m and match_paren(e, m.end() - 1) == len(e) - 1
                except ValueError: return
                if whole:
                    n = m.group(1)
                    if n in FUNCS and ENT.get(('ret', n)) not in (k, 'i'): ENT[('ret', n)] = k; changed = True
                    return
                en = expr_entity(e, f, lt)
                if en and en[0] != 'const' and ENT.get(en) not in (k, 'i') and word_typed(en):
                    ENT[en] = k; changed = True
            for m in re.finditer(r'(?<![\w>.])([A-Za-z_]\w*)\s*\(', code):
                n = m.group(1)
                if n not in PROTO: continue
                try: close = match_paren(code, m.end() - 1)
                except ValueError: continue
                args = split_args(code[m.end():close])
                ps = PROTO[n]['params']
                for i, a in enumerate(args):
                    if i >= len(ps): break
                    pk = ENT.get(('var', n, ps[i][1]))
                    if pk == 'i': continue
                    ak = typ(a)
                    if pk and not ak and n in RUNTIME:
                        try: en_ = expr_entity(strip_parens(a), f, lt)
                        except ValueError: en_ = None
                        if en_ and en_[0] != 'const' and ENT.get(en_) == 'i' and en_ not in INT_AS_FLOAT:
                            INT_AS_FLOAT.add(en_); warn('int-typed', en_, 'is a %s operand of %s in %s' % (pk, n, f.name))
                    if pk and not ak: mark(a, pk)
                    elif ak and not pk and n in FUNCS: ENT[('var', n, ps[i][1])] = ak; changed = True
            for m in re.finditer(r'(?<![=!<>])\s([^;{}\n]*?)\s=\s([^;]*?);', code):
                l, r = m.group(1), m.group(2)
                if re.match(r'^\s*(?:const )?(?:struct )?[A-Za-z_]\w*(?: \*+)?\s+\**[A-Za-z_]\w*', l): l = l.split()[-1].lstrip('*')
                lk, rk = typ(l), typ(r)
                if lk and not rk: mark(r, lk)
                elif rk and not lk: mark(l, rk)
            for m in re.finditer(r'\breturn\s+([^;]+);', code):
                rk = typ(m.group(1)); fk = ENT.get(('ret', f.name))
                if fk == 'i': continue
                if rk and not fk: ENT[('ret', f.name)] = rk; changed = True
                elif fk and not rk: mark(m.group(1), fk)
infer()
for (kind, *rest), k in list(ENT.items()):
    if kind == 'field' and k in ('f', 'd'):
        cn, off = rest
        fi = LAYOUT.get(cn, {}).get(off)
        if fi is not None and not fi.member: fi.kind = k
ENT = dict((k, v) for k, v in ENT.items() if v != 'i')

def report():
    print('tables: %d primary (%d with a secondary), %d secondary' % (len(PRIMARY), sum(1 for t in PRIMARY if t.secondary), len(TABLES) - len(PRIMARY)))
    def show(c, depth):
        own = [n for n in VIRTUAL_DECL.get(c.name, {})]
        lay = LAYOUT.get(c.name, {})
        print('%s%s%s  size=%s  methods=%d virtuals=%s fields=%d members=%s' % ('  ' * depth, c.name, ' +RootInterface' if c.iface else '',
              hex(c.size) if c.size else '?', len(c.methods), ','.join(own), len(lay),
              ','.join('%s@%x%s' % (fi.member, o, ('[%d]' % fi.count) if fi.count > 1 else '') for o, fi in lay.items() if fi.member)))
        for d in CLASSES.values():
            if d.base == c.name: show(d, depth + 1)
    for c in CLASSES.values():
        if c.base is None: show(c, 0)
    print('kinds:', collections.Counter(f.kind for f in FUNCS.values()))
    print('classed variables:', len(CLASSOF), 'accesses:', len(ACCESS), 'float entities:', collections.Counter(ENT.values()))
    unk = collections.Counter()
    for f in FUNCS.values():
        if f.kind == 'drop': continue
        for v in ptr_locals(f):
            if (f.name, v) not in CLASSOF and re.search(r'\*\((?:const )?[\w \*]+\)\(%s \+ ' % v, CODE[f.name]): unk[f.name] += 1
    print('functions with unclassed raw-access pointers:', len(unk), sum(unk.values()))
    for w in WARN: print('WARN', w)
    if '--layout' in sys.argv:
        for c in topo_classes():
            print('== %s (%s) base %s size %s' % (c.name, c.prefix, c.base, hex(c.size) if c.size else '?'))
            for o, fi in LAYOUT.get(c.name, {}).items():
                print('   +0x%03x %-26s %s%s' % (o, (fi.member + (' [%d]' % fi.count if fi.count > 1 else '')) if fi.member else fi.ctype + (' (%s)' % fi.kind if fi.kind else ''), fi.name, ''))

if __name__ == '__main__' and '--report' in sys.argv:
    report(); sys.exit(0)
if __name__ == '__main__' and '--unclassed' in sys.argv:
    for f in FUNCS.values():
        if f.kind == 'drop': continue
        for v in sorted(ptr_locals(f)):
            if (f.name, v) not in CLASSOF and re.search(r'\*\((?:const )?[\w \*]+\)\(%s \+ ' % v, CODE[f.name]):
                print(f.kind, f.name, v, local_types(f).get(v))
    sys.exit(0)
if __name__ == '__main__' and '--addrargs' in sys.argv:
    cnt = collections.Counter()
    for f in FUNCS.values():
        if f.kind == 'drop': continue
        code = CODE[f.name]
        for m in re.finditer(r'\b(swv_(?:Matrix4|Vec3|Vec4|Quaternion)\w*|swv_\w+|swv\w+_\w+)\(', code):
            try: close = match_paren(code, m.end() - 1)
            except ValueError: continue
            for i, a in enumerate(split_args(code[m.end():close])):
                am = re.match(r'^\(?(?:\([\w \*]+\))?\(?(\w+) \+ (0x[0-9a-f]+|\d+)\)?$', a.strip())
                if am and class_of(f, am.group(1)):
                    cnt[(class_of(f, am.group(1)), int(am.group(2), 0), re.sub(r'(Matrix4|Vec3|Vec4|Quaternion)\w*', r'\1*', m.group(1)) if re.match(r'swv_(Matrix4|Vec3|Vec4|Quaternion)', m.group(1)) else m.group(1), i)] += 1
    for k, n in sorted(cnt.items()): print(k, n)
    sys.exit(0)

# ================================================================ emission
# ---------------------------------------------------------------- C++ types
def base_type(t):
    return re.sub(r'\s+', ' ', t.replace('struct ', '').replace('const ', '')).strip()
def cpp_type(t, kind=None, cls=None):
    """C type -> C++ type; kind 'f' / 'd' retypes uint32 / float64; cls retypes an object pointer"""
    t = re.sub(r'\s+', ' ', t.replace('struct ', '')).strip()
    const = t.startswith('const ')
    t = re.sub(r'\bfloat64\b', 'double', t)
    t = re.sub(r'\bundefined4\b', 'uint32', t)
    if cls and t.endswith('*') and t.count('*') == 1:
        st = CLASSES[cls].struct
        return ('const ' if const else '') + cls + ' *'
    if kind == 'f': t = re.sub(r'\buint32\b', 'float', t)
    if kind == 'd': t = re.sub(r'\buint32\b', 'double', t)
    for c in CLASSES.values():
        if c.struct and re.search(r'\b%s\b' % c.struct, t): t = re.sub(r'\b%s\b' % c.struct, c.name, t)
    return t
def var_type(f, n):
    """the C++ type of a parameter / local of f"""
    lt = local_types(f); t = lt.get(n)
    if t is None: return None
    cls = CLASSOF.get((f.name, n)); nt = cpp_type(t, ENT.get(('var', f.name, n)), cls)
    if nt == t and cls in CLASSES and not CLASSES[cls].table and not has_iface(cls) and t.endswith('*') and t.count('*') == 1 and t.replace('const ', '').rstrip('* ').strip() in ('uint32', 'int32', 'uint8', 'float'):
        return ('const ' if t.startswith('const ') else '') + cls + ' *'   # a plain struct seen through its words
    return nt
def field_type(fi):
    if fi.member: return fi.member
    if fi.kind == 'f': return cpp_type(fi.ctype, 'f')
    if fi.kind == 'd': return cpp_type(fi.ctype, 'd')
    return cpp_type(fi.ctype)
def field_decl(fi):
    t = field_type(fi); n = fi.name
    if fi.count > 1 and not (fi.ctype or '').endswith(']'): n = '%s[%d]' % (n, fi.count)
    if '(*)' in t: return t.replace('(*)', '(*%s)' % n)   # a function pointer field
    if '[' in t:   # `uint32 transform[17]` from a typed struct
        b, dims = t.split('[', 1); return '%s %s[%s' % (b.strip(), fi.name, dims)
    return '%s%s%s' % (t, '' if t.endswith('*') else ' ', n)
def ret_type(f):
    if f.name in RETCLASS and (f.ret.endswith('*') or f.ret in ('uint32', 'int32')): return ('const ' if f.ret.startswith('const ') else '') + RETCLASS[f.name] + ' *'
    return cpp_type(f.ret, ENT.get(('ret', f.name)))
def decl_func(cname, method):
    """the function whose signature a virtual method keeps: the declaring class's, else any implementation"""
    d = DECLARES.get((cname, method), cname)
    g = VIRTUAL_DECL.get(d, {}).get(method)
    if g is not None: return g
    for x in topo_classes():
        if d in ancestors(x.name) or x.name == d:
            g = VIRTUAL_DECL.get(x.name, {}).get(method)
            if g is not None: return g
    return None
def sig_params(f):
    """the parameters that make the C++ signature: an override takes its declaring function's types"""
    params = f.params
    if f.kind == 'virtual' and f.method:
        g = decl_func(f.cls, f.method)
        if g is not None and g is not f and len(g.params) == len(f.params):
            params = [(gt, fn) for (gt, gn), (ft, fn) in zip(g.params, f.params)]
            src = g
        else: src = f
    else: src = f
    return params, src
CPP_KEYWORDS = set('template this class new delete operator typename virtual public private protected namespace using friend explicit mutable export true false bool and or not xor try catch throw'.split())
def param_decls(f, skip_self=True):
    params, src = sig_params(f)
    out = []; aliases = []; f.param_aliases = aliases
    for i, (t, n) in enumerate(params):
        if skip_self and f.kind in ('method', 'virtual', 'ctor', 'dtor', 'vdtor') and i == f.self_index: continue
        if f.kind in ('dtor', 'vdtor') and i == 1: continue
        if i in f.drop_idx: continue   # a stateless class's object
        sn = src.params[i][1] if i < len(src.params) else n
        if src is f:
            tt = HAND_PARAM_TYPE.get((f.name, n), cpp_type(t, ENT.get(('var', f.name, n)), CLASSOF.get((f.name, n))))
        else:
            tt = HAND_PARAM_TYPE.get((src.name, sn), cpp_type(t, ENT.get(('var', src.name, sn)), CLASSOF.get((src.name, sn))))
            own = HAND_PARAM_TYPE.get((f.name, n), cpp_type(f.params[i][0], ENT.get(('var', f.name, n)), CLASSOF.get((f.name, n))))
            stepped = _norm(f.params[i][0]) in ('uint8*', 'constuint8*') and (re.search(r'(?<![\w>.])%s(?: [-+] |\[)' % re.escape(n), CODE[f.name])
                                                                 or re.search(r'[-+] %s\b' % re.escape(n), CODE[f.name]))
            if stepped: own = tt   # a byte pointer the listing steps in bytes keeps the declaring slot's type
            if own != tt and '(' not in tt and '[' not in tt and '(' not in own and '[' not in own:
                base = re.sub(r'\bconst\b|\*|\s', '', tt)
                pn = n + {'uint8': 'Bytes', 'float': 'Floats'}.get(base, 'Raw')
                aliases.append('%s%s%s = (%s)%s;' % (own, '' if own.endswith('*') else ' ', n, own, pn)); n = pn
        if n in CPP_KEYWORDS: n += '_'
        if '(*)' in tt: out.append(tt.replace('(*)', '(*%s)' % n))
        elif '[' in tt:
            b, dims = tt.split('[', 1); out.append('%s %s[%s' % (b.strip(), n, dims))
        else: out.append('%s%s%s' % (tt, '' if tt.endswith('*') else ' ', n))
    return ', '.join(out)
def method_ret(f):
    if f.kind == 'virtual' and f.method:
        g = decl_func(f.cls, f.method)
        if g is not None and g is not f:
            r = ret_type(g)
            if r != ret_type(f):
                # covariant pointer returns are fine; a word / pointer difference takes the declaring one
                return r
    return ret_type(f)
NONCONST = None
def settle_const():
    """methods whose object parameter the listing has const but which call a non-const method on it: not const"""
    global NONCONST
    NONCONST = set()
    callre = re.compile(r'\b(swv\w+|thunk_\w+)\s*\(')
    changed = True
    while changed:
        changed = False
        for g in FUNCS.values():
            if g.name in NONCONST or g.kind not in ('method', 'virtual') or g.self_index is None or not g.params or not g.cls: continue
            if not g.params[g.self_index][0].startswith('const '): continue
            sn = g.params[g.self_index][1]
            for cn in set(callre.findall(CODE[g.name])):
                h = FUNCS.get(strip_thunk(cn))
                if h is None or h.kind not in ('method', 'virtual') or h.self_index is None or not h.cls: continue
                if h.cls != g.cls and h.cls not in ancestors(g.cls) and g.cls not in ancestors(h.cls): continue
                if h.params[h.self_index][0].startswith('const ') and h.name not in NONCONST: continue
                if re.search(r'\b%s\s*\(\s*(?:\((?:const )?[\w ]+\*\)\s*)?%s\s*[,)]' % (re.escape(cn), re.escape(sn)), CODE[g.name]):
                    NONCONST.add(g.name); changed = True; break
def emitted_const(f):
    """whether the C++ method is declared const (an override takes its declaring slot's constness)"""
    if f.kind == 'method': return is_const_method(f)
    if f.kind == 'virtual' and f.method:
        g = decl_func(f.cls, f.method)
        return is_const_method(g) if g is not None else is_const_method(f)
    return False
def is_const_method(f):
    if NONCONST is None: settle_const()
    return f.kind in ('method', 'virtual') and f.self_index is not None and f.params and f.params[f.self_index][0].startswith('const ') and f.name not in NONCONST
def signature(f, in_class=False):
    params = param_decls(f)
    if f.kind == 'ctor': return ('%s(%s)' % (f.cls, params)) if in_class else '%s::%s(%s)' % (f.cls, f.cls, params)
    if f.kind in ('dtor', 'vdtor'):
        if in_class: return '%s~%s()' % ('virtual ' if f.kind == 'vdtor' else '', f.cls)
        return '%s::~%s()' % (f.cls, f.cls)
    ret = method_ret(f)
    const = ' const' if is_const_method(f) and f.kind == 'method' else ''
    if f.kind == 'virtual':
        g = decl_func(f.cls, f.method); const = ' const' if (g is not None and is_const_method(g)) or (g is None and is_const_method(f)) else ''
    if in_class:
        pre = 'virtual ' if f.kind == 'virtual' else ('static ' if f.kind == 'static' else '')
        return '%s%s%s%s(%s)%s' % (pre, ret, '' if ret.endswith('*') else ' ', f.method, params, const)
    name = cpp_name(f)
    return '%s%s%s(%s)%s' % (ret, '' if ret.endswith('*') else ' ', name, params, const)

# ---------------------------------------------------------------- the header
def class_comment(c):
    t = c.table
    parts = ['%s_* in the listing' % c.prefix if c.prefix else '']
    if t: parts.append('engine vtable %s%s' % (t.name.replace('VTABLE_', '0x'), (' and %s at +4' % t.secondary.name.replace('VTABLE_', '0x')) if t.secondary else ''))
    if c.struct: parts.append('the listing\'s struct %s' % c.struct)
    return '; '.join(p for p in parts if p)
def own_virtuals(c):
    """[(method, Func or None)] the class declares or overrides, in slot order"""
    out = []; seen = set()
    for n, g in VIRTUAL_DECL.get(c.name, {}).items():
        if n not in seen: seen.add(n); out.append((n, g))
    return out
def pure_sig(cname, n):
    g = decl_func(cname, n)
    return g
def emit_class(c):
    out = []
    bases = []
    if c.base: bases.append(c.base)
    if c.iface: bases.append('RootInterface')
    kw = 'class' if (c.table or c.base or c.iface or c.name in ('RootObject', 'RootInterface')) else 'struct'
    out.append('/* ---- %s: %s ---- */\n' % (c.name, class_comment(c)))
    out.append('%s %s%s {\n' % (kw, c.name, (' : ' + ', '.join('public ' + b for b in bases)) if bases else ''))
    if kw == 'class': out.append('public:\n')
    ctors = [f for f in c.methods if f.kind == 'ctor']; dtors = [f for f in c.methods if f.kind in ('dtor', 'vdtor')]
    lines = []
    if ctors or c.name in INLINE_CTOR_CLASSES:
        for f in ctors: lines.append('    %s;   /* %s, 0x%08X */\n' % (signature(f, True), f.name, f.addr))
        if not ctors: lines.append('    %s();   /* the inline construction of %s */\n' % (c.name, INLINE_CTOR_CLASSES[c.name]))
    elif c.name == 'RootObject' or c.name == 'RootInterface': pass
    for f in dtors: lines.append('    %s;   /* %s, 0x%08X */\n' % (signature(f, True), f.name, f.addr))
    if c.name in ('RootObject', 'RootInterface') and not dtors: lines.append('    virtual ~%s() {}\n' % c.name)
    if lines: out.extend(lines); out.append('\n')
    lines = []
    for n, g in own_virtuals(c):
        if g is None:
            d = decl_func(c.name, n)
            if d is None: warn('pure virtual without any implementation', c.name, n); continue
            ret = method_ret(d); const = ' const' if is_const_method(d) else ''
            lines.append('    virtual %s%s%s(%s)%s = 0;   /* pure (rt_pvfn) */\n' % (ret, '' if ret.endswith('*') else ' ', n, param_decls(d), const))
        elif g.cls == c.name and g.method and n != '~' and g.method != n:   # the table holds the function in two slots
            args = ', '.join(re.sub(r'^.*?(\w+)(\[.*)?$', r'\1', d) for d in param_decls(g).split(', ') if d)
            call = ('return %s(%s);' if method_ret(g) != 'void' else '%s(%s);') % (g.method, args)
            lines.append('    %s { %s }   /* the table holds %s again (%s) */\n' % (signature(g, True).replace(' %s(' % g.method, ' %s(' % n, 1), call, g.name, g.method))
        elif g.cls == c.name: lines.append('    %s;   /* %s, 0x%08X */\n' % (signature(g, True), g.name, g.addr))
    declared = set(n for n, g in own_virtuals(c))
    for f in c.methods:
        if f.kind == 'virtual' and f.method and f.method not in declared and not any(f.method in VIRTUAL_DECL.get(a, {}) for a in ancestors(c.name)):
            lines.append('    %s;   /* %s, 0x%08X (no table slot) */\n' % (signature(f, True), f.name, f.addr))
    if lines: out.extend(lines); out.append('\n')
    lines = []
    for f in c.methods:
        if f.kind == 'method': lines.append('    %s;   /* %s, 0x%08X */\n' % (signature(f, True), f.name, f.addr))
    for f in c.methods:
        if f.kind == 'static': lines.append('    %s;   /* %s, 0x%08X */\n' % (signature(f, True), f.name, f.addr))
    if lines: out.extend(lines); out.append('\n')
    # the fields, padded to the binary's layout
    lay = LAYOUT.get(c.name, {})
    lo = 0 if c.base is None else CLASSES[c.base].size
    if c.name in ('RootObject', 'RootInterface'): lo = 4
    elif c.iface: lo = max(lo, 0xc)
    elif c.table or c.base: lo = max(lo, 4)
    pos = lo; fl = []
    for off, fi in lay.items():
        if fi.sub: continue
        if off < pos:
            if off < lo: continue
            warn('overlapping fields', c.name, hex(off), fi.name); continue
        if off > pos: fl.append('    uint8 pad_%02x[0x%x];\n' % (pos, off - pos))
        d = field_decl(fi)
        com = (getattr(fi, 'comment', None) or '').strip()
        com = re.sub(r'\s+', ' ', com.replace('/*', '').replace('*/', '')).strip()
        if len(com) > 90: com = com[:87].rstrip() + '...'
        fl.append('    %s;%s/* +0x%02x%s */\n' % (d, ' ' * max(1, 34 - len(d)), off, (' ' + com) if com else ''))
        pos = off + fi.size()
    if c.size is not None and pos < c.size: fl.append('    uint8 pad_%02x[0x%x];\n' % (pos, c.size - pos))
    if c.size is not None and pos > c.size: warn('fields past the size', c.name, hex(pos), hex(c.size))
    if fl: out.extend(fl)
    out.append('};\n\n')
    return ''.join(out)

INLINE_CTOR_CLASSES = {}   # class -> the _New function whose inline construction is the constructor
for f in FUNCS.values():
    if f.kind == 'static' and f.method == 'create' and f.cls and not CLASSES[f.cls].ctor:
        code = CODE[f.name]
        if re.search(r'VTABLE_[0-9A-F]+', code): INLINE_CTOR_CLASSES[f.cls] = f.name

HEADER_TOP = '''/*
 * swv21brew.hpp - swv21brew.mod (the Swerve engine, class 0x0102bbfc) as C++: the native object classes, the
 * BREW-facing wrapper functions (namespace api) and the free routines (namespace swv).
 *
 * Generated from the C listing (swv21brew.c, swv21brew.h, swv_types.h, swv_vtables.h) by tools/cpp_convert_swv.py,
 * see README.md. Every class keeps the layout of the object in the binary (layout_check.cpp holds the sizes and
 * offsets): a native object has the class's own vtable pointer at +0 (RootObject) and, for the classes other code
 * holds through ISwerveObject.pNative, a second one at +4 (RootInterface); gcc lays `class X : public RootObject,
 * public RootInterface` out the same way. The methods' comments are the listing's and name the functions by their
 * C names (NAMES.md maps them).
 */
#ifndef SWV21BREW_HPP
#define SWV21BREW_HPP

#include "../rt/rt.hpp"
#include "swv_types.hpp"
#include "swv_data.hpp"
extern "C" {
#include "../../zlib/zlib.h"
#include "../../libpng/png.h"
}

namespace swv {

'''
def emit_header():
    out = [HEADER_TOP]
    for c in topo_classes(): out.append('%s %s;\n' % ('class' if (c.table or c.base or c.iface or c.name in ('RootObject', 'RootInterface')) else 'struct', c.name))
    out.append('\n')
    for c in topo_classes(): out.append(emit_class(c))
    out.append('/* ---- the free routines of the engine (swv_* in the listing) ---- */\n')
    for f in FUNCS.values():
        if f.kind == 'free':
            asm_ = '#ifndef KHVC_ASM_RUNTIME' in banner_and_comment(f)   # rt/setjmp.S defines it: C linkage
            out.append('%s%s;   /* %s, 0x%08X%s */\n' % ('extern "C" ' if asm_ else '', re.sub(r'\bswv::', '', signature(f), 1), f.name, f.addr, ' (rt/setjmp.S)' if asm_ else ''))
    out.append('\n/* ---- the fdlibm routines of the module (the C library\'s sin, cos, tan, sqrt, ...), see math.cpp ---- */\nnamespace Math {\n    using namespace ::Math;   /* the run-time\'s fromWords / highWord / lowWord / fabsf (rt.hpp) */\n')
    for f in FUNCS.values():
        if f.kind == 'math':
            ret = ret_type(f)
            out.append('    %s%s%s(%s);   /* %s, 0x%08X */\n' % (ret, '' if ret.endswith('*') else ' ', MATH_NAMES[f.name], param_decls(f), f.name, f.addr))
    out.append('}\n\n/* ---- the BREW-facing wrappers: the ISwerveObject / IGraphics3D / ISwerve slots (the listing\'s swvX_Y(po, ...)) ---- */\nnamespace api {\n')
    for f in FUNCS.values():
        if f.kind == 'wrapper': out.append('    %s;   /* %s, 0x%08X */\n' % (signature(f).replace('api::', ''), f.name, f.addr))
    out.append('}\n\n/* ---- the BREW glue: AEEModGen / the ISwerve factory, the wrapper vtables, the error frames ---- */\n')
    for f in FUNCS.values():
        if f.kind == 'glue':
            asm_ = '#ifndef KHVC_ASM_RUNTIME' in banner_and_comment(f)   # rt/setjmp.S defines it: C linkage
            out.append('%s%s;   /* 0x%08X%s */\n' % ('extern "C" ' if f.name == 'AEEMod_Load' or asm_ else '', signature(f), f.addr, ' (rt/setjmp.S)' if asm_ else ''))
    out.append('\n#include "hand/cleanup_holder.hpp"\n#include "hand/runtime.hpp"\n}   /* namespace swv */\n\n#endif /* SWV21BREW_HPP */\n')
    return ''.join(out)

MATH_NAMES = {}
for f in FUNCS.values():
    if f.kind == 'math':
        MATH_NAMES[f.name] = re.sub(r'^math_', '', f.name) if f.name.startswith('math_') else re.sub(r'^swv_', '', f.name)
        MATH_NAMES[f.name] = MATH_NAMES[f.name][0].lower() + camel(MATH_NAMES[f.name])[1:] if '_' in MATH_NAMES[f.name] else MATH_NAMES[f.name]

def emit_layout_check():
    out = ['/* layout_check.cpp - the classes keep the binary\'s object layout: compiled, never run (a wrong size or offset\n   is a compile error). */\n#include "swv21brew.hpp"\nusing namespace swv;\n#define CHECK2(c, n) typedef char check_##n[(c) ? 1 : -1]\n#define CHECK1(c, n) CHECK2(c, n)\n#define CHECK(c) CHECK1(c, __LINE__)\n#define OFFSET(T, f) ((unsigned long)&((T *)1024)->f - 1024)\n']
    for c in topo_classes():
        if c.size is None: continue
        out.append('CHECK(sizeof(%s) == 0x%x);\n' % (c.name, c.size))
        lo = 0 if c.base is None else CLASSES[c.base].size
        pos = 0
        for off, fi in sorted(LAYOUT.get(c.name, {}).items()):
            if off >= (lo or 0) and not fi.sub and off >= pos: out.append('CHECK(OFFSET(%s, %s) == 0x%x);\n' % (c.name, fi.name, off))
            if not fi.sub: pos = max(pos, off + fi.size())
    return ''.join(out)

def emit_types():
    """swv_types.hpp: the enums, the plain structs and the ISwerve* C tables of swv_types.h (the classes are in swv21brew.hpp)"""
    out = ['/*\n * swv_types.hpp - the engine\'s shared types (from swv_types.h): the class ids, object types, error codes, animation\n * targets, the ISwerve / ISwerveObject / IGraphics3D vtables the engine fills at run time, the globals.\n */\n#ifndef SWV_TYPES_HPP\n#define SWV_TYPES_HPP\n#include "../rt/rt.hpp"\n#define COMMON_H   /* the C tree\'s common.h: its types come from brew.hpp (C++ has bool); what zlib / libpng need: */\ntypedef unsigned char byte;\ntypedef long long int64; typedef unsigned long long uint64;   /* the run-time division helpers\' prototypes */\nextern "C" {\n#include "../../zlib/zlib.h"\n}\n\n']
    class_structs = set(c.struct for c in CLASSES.values() if c.struct)
    for m in re.finditer(r'^typedef enum \w+ \{.*?\n\} \w+;[^\n]*\n', types_h, re.M | re.S): out.append(m.group(0) + '\n')
    for m in re.finditer(r'^typedef struct (\w+) \1;\n', types_h, re.M): out.append(m.group(0))
    out.append('\n')
    for m in re.finditer(r'(/\*(?:[^*]|\*(?!/))*\*/\n)?typedef struct (\w+) \{.*?\n\} \2;[^\n]*\n', types_h, re.M | re.S):
        if m.group(2) in class_structs or m.group(2) == 'SwvSkinBone': continue
        text = m.group(0)
        out.append(re.sub(r'(?<!typedef )struct ', '', text) + '\n')
    for m in re.finditer(r'^typedef struct (SwvSkinBone) \{.*?\n\} \1;[^\n]*\n', types_h, re.M | re.S): out.append(m.group(0) + '\n')
    for m in re.finditer(r'^struct (\w+) \{.*?\};[^\n]*\n', types_h, re.M | re.S):   # the ISwerve / ISwerveObject / IGraphics3D objects
        if m.group(1) not in class_structs: out.append(m.group(0) + '\n')
    tl = types_h.splitlines()
    starts = [i for i, l in enumerate(tl) if l.startswith('#define SWV_ANIM_BIT')]
    ends = [i for i, l in enumerate(tl) if l.startswith('#define SWV_ANIMATED_')]
    if starts and ends:
        e = ends[-1]
        while tl[e].rstrip().endswith('\\'): e += 1
        out.append('\n'.join(tl[starts[0]:e + 1]) + '\n\n')   # the animated-property masks
    out.append('#endif /* SWV_TYPES_HPP */\n')
    return ''.join(out)

def short_com(com):
    """a header comment shortened to one line, its delimiters kept closed"""
    com = re.sub(r'\s+', ' ', com).strip()
    com = re.sub(r'^/\*\s*', '', com); com = re.sub(r'\s*\*/$', '', com)
    if len(com) > 100: com = com[:97] + '...'
    return '/* %s */' % com if com else ''
def emit_data():
    """swv_data.hpp: the named constants of swv21brew.h the C++ code still uses (the word / integer / float literal
    names are written as literals)"""
    out = ['/*\n * swv_data.hpp - the named constants of the engine (from swv21brew.h). The WORD_HEXADECIMAL_* / INTEGER_* / FLOAT_*\n * names of the listing are written as literals in the C++; the *_LOW_WORD / *_HIGH_WORD pairs are doubles.\n */\n#ifndef SWV_DATA_HPP\n#define SWV_DATA_HPP\n\n']
    used = set()
    for f in FUNCS.values():
        if f.kind == 'drop': continue
        for m in re.finditer(r'\b([A-Z][A-Z0-9_]{3,})\b', CODE[f.name]): used.add(m.group(1))
    seen_d = set()
    for m in re.finditer(r'^#define (\w+)\s+(\(?[^\s/]+\)?)\s*(/\*.*?\*/)?', mod_h, re.M | re.S):
        name, val, com = m.group(1), m.group(2), m.group(3) or ''
        if name.startswith(('WORD_HEXADECIMAL_', 'INTEGER_', 'FLOAT_', 'SWV21BREW_H', 'ADDRESS_OF_FUNCTION')): continue
        if name.endswith(('_LOW_WORD', '_HIGH_WORD')):
            if name in used: out.append('static const uint32 %s = %s;\n' % (name, val))
            base = re.sub(r'_(LOW|HIGH)_WORD$', '', name)
            if base in DOUBLE_CONSTS and base not in seen_d and (base in used or name in used):
                seen_d.add(base)
                lo, hi = DOUBLE_CONSTS[base]
                d = struct.unpack('<d', struct.pack('<II', lo, hi))[0]
                if d != d or d in (float('inf'), float('-inf')):
                    out.append('static const union { uint32 words[2]; double value; } %s_BITS = { { 0x%08Xu, 0x%08Xu } };\n#define %s (%s_BITS.value)\n' % (base, lo, hi, base, base))
                else: out.append('static const double %s = %s;%s\n' % (base, double_lit(lo, hi), ('   ' + short_com(com)) if com else ''))
            continue
        if name not in used: continue
        com = short_com(com)
        if val.startswith('('): out.append('#define %s %s%s\n' % (name, val, ('   ' + com) if com else ''))
        else: out.append('static const uint32 %s = %s;%s\n' % (name, val, ('   ' + com) if com else ''))
    for m in re.finditer(r'^static const \w+ (\w+)\[\d*\] = (?:\{[^}]*\}|"[^"]*");', mod_h, re.M):
        if m.group(1) in used: out.append(m.group(0) + '\n')
    out.append('\n#endif /* SWV_DATA_HPP */\n')
    return ''.join(out)

def emit_names():
    rows = ['| C name | C++ | address |', '|---|---|---|']
    for f in FUNCS.values():
        if f.kind == 'drop': how = 'dropped (%s)' % ('the compiler\'s run-time' if f.name in RUNTIME else 'a thunk, calls go to the target')
        elif f.kind == 'math': how = '`Math::%s`' % MATH_NAMES[f.name]
        else: how = '`%s`' % cpp_name(f)
        rows.append('| `%s` | %s | 0x%08X |' % (f.name, how, f.addr))
    return '# swv21brew.mod: the C listing\'s functions and their C++ forms\n\n' + '\n'.join(rows) + '\n'

def emit_names_json():
    d = collections.OrderedDict()
    for f in FUNCS.values():
        d[f.name] = dict(cpp=(cpp_name(f) if f.kind != 'drop' else None), kind=f.kind, cls=f.cls, addr=f.addr, method=f.method, self_index=f.self_index)
    return json.dumps(d, indent=1)

import struct, json
if __name__ == '__main__' and '--header' in sys.argv:
    os.makedirs(OUT, exist_ok=True)
    wr(os.path.join(OUT, 'swv21brew.hpp'), emit_header())
    wr(os.path.join(OUT, 'swv_types.hpp'), emit_types())
    wr(os.path.join(OUT, 'swv_data.hpp'), emit_data())
    wr(os.path.join(OUT, 'layout_check.cpp'), emit_layout_check())
    for w in WARN: print('WARN', w)
    sys.exit(0)
TRACE = sys.argv[sys.argv.index('--trace') + 1] if '--trace' in sys.argv else None
if __name__ == '__main__' and '--join' in sys.argv:
    a_, b_ = sys.argv[sys.argv.index('--join') + 1].split(',')
    print('ancestors', a_, ancestors(a_), b_, ancestors(b_), 'join', join_class(a_, b_), 'meet', meet_class(a_, b_)); sys.exit(0)
if __name__ == '__main__' and '--why' in sys.argv:
    for fn in sys.argv[sys.argv.index('--why') + 1].split(','):
        print('==', fn)
        for (n, v), c in sorted(CLASSOF.items()):
            if n != fn: continue
            print('   %-20s %-22s %s%s%s  <-%s%s' % (v, c, 'SURE ' if (n, v) in SURE else '', 'SETTLED ' if (n, v) in SETTLED else '', ('ARGS=' + str(ARGCLS[(n, v)]) + ' (' + ARGWHY.get((n, v), '').strip() + ')') if (n, v) in ARGCLS else '', WHY.get((n, v), ''), ' body=' + str(BODYCLS.get((n, v))) if (n, v) in BODYCLS else ''))
    sys.exit(0)
if __name__ == '__main__' and '--debug' in sys.argv:
    for cn in sys.argv[sys.argv.index('--debug') + 1].split(','):
        c = CLASSES[cn]
        print('==', cn, 'size', hex(c.size) if c.size is not None else None, 'base', c.base, 'ctor', c.ctor.name if c.ctor else None, 'members', {hex(k): v for k, v in MEMBERS.get(cn, {}).items()})
        print('   slots', class_slots(c))
        print('   ACCESS', {hex(o): dict(v) for (cn_, o), v in ACCESS.items() if cn_ == cn})
        print('   VSLOT', {k: v for k, v in VSLOT.items() if k[0] == cn})
        print('   VIRTUAL_DECL', {k: (v.name if v else None) for k, v in VIRTUAL_DECL.get(cn, {}).items()})
        print('   DECLARES', {k: v for k, v in DECLARES.items() if k[0] == cn})
        for o, fi in LAYOUT.get(cn, {}).items(): print('   +0x%03x %s %s %s %s' % (o, fi.member or fi.ctype, fi.name, fi.count, ENT.get(('field', cn, o)) or fi.kind or ''))
    sys.exit(0)

# ================================================================ body rewriting
CMP = {'FLOAT_LT': '<', 'FLOAT_LE': '<=', 'FLOAT_GT': '>', 'FLOAT_GE': '>=', 'FLOAT_EQ': '==', 'FLOAT_NE': '!=',
       'DOUBLE_LESS': '<', 'DOUBLE_LESS_EQUAL': '<=', 'DOUBLE_EQUAL': '=='}
FLOAT_BUILD = {'swv_fadd': '({0} + {1})', 'swv_fsub': '({0} - {1})', 'swv_frsb': '({1} - {0})', 'swv_fmul': '({0} * {1})',
               'swv_fdiv': '({0} / {1})', 'swv_frdiv': '({1} / {0})', 'swv_fflt': '(float){0}', 'swv_ffltu': '(float){0}', 'swv_ffix': 'static_cast<int32>({0})',
               'swv_f2d': '(double){0}', 'swv_d2f': '(float){0}', 'double_to_float_checked': '(float){0}',
               'swv_dadd': '({0} + {1})', 'swv_dsub': '({0} - {1})', 'swv_drsb': '({1} - {0})', 'swv_dmul': '({0} * {1})',
               'swv_ddiv': '({0} / {1})', 'swv_drdiv': '({1} / {0})', 'swv_dflt': '(double){0}', 'swv_dfix': 'static_cast<int32>({0})',
               'swv_dsqrt': 'Math::ieeeSqrt({0})', 'swv_drem': 'Math::remainder({0}, {1})'}
FLOAT_KIND = {}
for n in FLOAT_BUILD: FLOAT_KIND[n] = 'd' if n.startswith('swv_d') or n in ('double_to_float_checked',) else 'f'
for n in ('swv_fflt', 'swv_ffltu', 'swv_dflt'): FLOAT_KIND[n] = None

def lit_arg(a, kind):
    a = a.strip()
    t = re.match(r'^(.*?) \? ([\w\->.\[\]]+) : ([\w\->.\[\]]+)$', a)
    if t and kind: return '%s ? %s : %s' % (t.group(1), lit_arg(t.group(2), kind), lit_arg(t.group(3), kind))
    m = re.match(r'^(?:\((?:uint32|int32|int)\))?\s*(0x[0-9a-fA-F]+|\d+)u?$', a)
    if m and kind == 'f':
        v = int(m.group(1), 0)
        return a if v == 0 else float_lit(v)
    if m and kind == 'd' and int(m.group(1), 0) == 0: return '0.0'
    return a
def paren_if_needed(e):
    e = e.strip()
    if re.match(r'^-?[\w\->.\[\]]+$', e) or (e.startswith('(') and match_paren(e, 0) == len(e) - 1): return e
    if re.match(r'^[\w:]+\(', e) and match_paren(e, e.index('(')) == len(e) - 1: return e
    return '(%s)' % e
def rewrite_compares(code):
    """(swv_fcmp_X(a, b), !?MACRO(a, b)) -> (a op b)"""
    pos = 0
    while True:
        m = re.compile(r'(?<![\w>.])(swv_[fd]cmp_[abc])\s*\(').search(code, pos)
        if not m: return code
        try: c1 = match_paren(code, m.end() - 1)
        except ValueError: pos = m.end(); continue
        m2 = re.compile(r'(?:\s|\x01\d+\x01)*,(?:\s|\x01\d+\x01)*(!?)\s*((?:FLOAT|DOUBLE)_\w+)\s*\(').match(code, c1 + 1)
        if not m2 or m2.group(2) not in CMP:
            # `(swv_fcmp_c(a, b), a > b)`: the compare written out
            m3 = re.compile(r'(?:\s|\x01\d+\x01)*,(?:\s|\x01\d+\x01)*((?:[^;()]|\([^;()]*\))*?)\)').match(code, c1 + 1)
            if m3:
                kind = 'f' if code[m.start() + 4] == 'f' else 'd'
                a, b = split_args(code[m.end():c1])
                expr = m3.group(1).strip()
                expr = re.sub(r'\[[^\]]*\]|(?<![\w.])(0x[0-9a-fA-F]+|\d+)u?\b',
                              lambda mm: mm.group(0) if mm.group(0).startswith('[') or (mm.group(1).startswith('0x') and int(mm.group(1), 16) >= 0x7f000000) else lit_arg(mm.group(1), kind), expr)
                rep = '(%s)' % expr
                if m.start() > 0 and code[m.start() - 1] == '(': code = code[:m.start() - 1] + rep + code[m3.end():]; pos = m.start() - 1
                else: code = code[:m.start()] + rep[1:-1] + code[m3.end() - 1:]; pos = m.start()
                continue
            warn('compare form', code[m.start():c1 + 40].replace('\n', ' ')); pos = m.end(); continue
        c2 = match_paren(code, m2.end() - 1)
        kind = 'f' if m2.group(2).startswith('FLOAT') else 'd'
        a, b = split_args(code[m2.end():c2])
        rep = '(%s %s %s)' % (paren_if_needed(lit_arg(a, kind)), CMP[m2.group(2)], paren_if_needed(lit_arg(b, kind)))
        if m2.group(1): rep = '!' + rep
        # the enclosing parentheses of the comma expression
        if m.start() > 0 and code[m.start() - 1] == '(' and c2 + 1 < len(code) and code[c2 + 1] == ')':
            code = code[:m.start() - 1] + rep + code[c2 + 2:]; pos = m.start() - 1
        else:
            code = code[:m.start()] + rep + code[c2 + 1:]; pos = m.start()
def rewrite_div(code):
    pos = 0
    while True:
        m = re.compile(r'(?<![\w>.])(swv_rt_sdiv|swv_rt_udiv)\s*\(').search(code, pos)
        if not m: break
        close = match_paren(code, m.end() - 1)
        d, n = split_args(code[m.end():close])
        tail = re.compile(r'\s*\.\s*(low|high)').match(code, close + 1)
        d = paren_if_needed(d); n = paren_if_needed(n)
        if m.group(1) == 'swv_rt_udiv': n = '(uint32)' + n
        if tail: rep = '(%s %s %s)' % (n, '/' if tail.group(1) == 'low' else '%', d); end = tail.end()
        else: rep = '(%s / %s)' % (n, d); end = close + 1; warn('division result used whole', code[m.start():close + 1])
        code = code[:m.start()] + rep + code[end:]; pos = m.start()
    # the 64-bit helpers: ll_mul(aLow, aHigh, bLow, bHigh) etc. on word pairs -> long long arithmetic
    pos = 0
    while True:
        m = re.compile(r'(?<![\w>.])(ll_mul_int|ll_mul|ll_sdiv|ll_udiv)\s*\(').search(code, pos)
        if not m: return code
        close = match_paren(code, m.end() - 1)
        args = [a.strip() for a in split_args(code[m.end():close])]
        def pair(lo, hi, signed=True):
            return '(%s)Math::fromHalves(%s, %s)' % ('long long' if signed else 'unsigned long long', hi, lo)
        if m.group(1) == 'll_mul_int': rep = '(%s * (long long)%s)' % (pair(args[0], args[1]), paren_if_needed(args[2]))
        elif m.group(1) == 'll_mul': rep = '(%s * %s)' % (pair(args[0], args[1]), pair(args[2], args[3]))
        elif m.group(1) == 'll_sdiv': rep = '(%s / %s)' % (pair(args[0], args[1]), pair(args[2], args[3]))
        else: rep = '(%s / %s)' % (pair(args[0], args[1], False), pair(args[2], args[3], False))
        tail = re.compile(r'\s*\.\s*(low|high)').match(code, close + 1)
        if tail:
            rep = ('(uint32)%s' if tail.group(1) == 'low' else '(int32)(%s >> 32)') % rep; end = tail.end()
        else: end = close + 1
        code = code[:m.start()] + rep + code[end:]; pos = m.start()

# ---- virtual calls
C_IFACES = ('ISwerve', 'ISwerveObject', 'IGraphics3D')   # C structs in swv_types.hpp, not brew.hpp classes
def c_iface(obj, lt):
    root = re.match(r'^\(?\*?(\w+)\)?$', obj.strip())
    t = lt.get(root.group(1)) if root else None
    return t is not None and t.replace('const ', '').rstrip('* ').strip() in C_IFACES
def rewrite_interface_calls(code, f, lt):
    """(*E->pvt->M)(E, args) and E->pvt->M(E, args) -> E->M(args): the BREW interfaces are C++ classes in brew.hpp"""
    pos = 0
    while True:
        m = re.compile(r'->pvt->(\w+)\s*\)\s*\(').search(code, pos)
        if not m: break
        i = m.start() - 1; depth = 0
        while i >= 0:
            ch = code[i]
            if ch == ')': depth += 1
            elif ch == '(':
                if depth == 0: break
                depth -= 1
            i -= 1
        if i < 0 or code[i + 1] != '*': warn('interface call form', code[max(0, i):m.end() + 20].replace('\n', ' ')); pos = m.end(); continue
        obj = code[i + 2:m.start()].strip()
        if c_iface(obj, lt): pos = m.end(); continue
        close = match_paren(code, m.end() - 1)
        args = split_args(code[m.end():close])
        if not args or re.sub(r'\s+', '', strip_casts(args[0])) != re.sub(r'\s+', '', strip_casts(obj)):
            warn('interface call: first argument is not the object', obj, args[:1])
        rep = '%s->%s(%s)' % (paren_if_needed(obj), m.group(1), ', '.join(a.strip() for a in args[1:]))
        code = code[:i] + rep + code[close + 1:]; pos = i
    pos = 0
    while True:
        m = re.compile(r'([\w\->.\[\]]+)->pvt->(\w+)\s*\(').search(code, pos)
        if not m: break
        if c_iface(m.group(1), lt): pos = m.end(); continue
        close = match_paren(code, m.end() - 1)
        args = split_args(code[m.end():close]); obj = m.group(1)
        if not args or re.sub(r'\s+', '', strip_casts(args[0])) != re.sub(r'\s+', '', obj):
            a0 = strip_casts(args[0]).strip() if args else ''
            if not (re.match(r'^\w+$', a0) and re.match(r'^\w+$', obj) and lt.get(a0) is not None and lt.get(a0) == lt.get(obj)):
                warn('interface call (plain form): first argument is not the object', obj, args[:1]); pos = m.end(); continue
        rep = '%s->%s(%s)' % (obj, m.group(2), ', '.join(a.strip() for a in args[1:]))
        code = code[:m.start()] + rep + code[close + 1:]; pos = m.start()
    return code

LOADER_FIELDS = {0xc: ('image', 'ISwerveObject *'), 0x10: ('loaded', 'int32'), 0x14: ('stream', 'void *'), 0x18: ('read', None)}
EXT_SLOTS = {1: ('Ext101Vtbl', 'Release'), 2: ('Ext101Vtbl', 'Read'), 4: ('Ext100Vtbl', 'Open'), 5: ('Ext100Vtbl', 'OpenEntry')}
IMAGE2D_SLOTS = {0x48: 'InitFromPixels', 0x4c: 'InitFromPalette'}
def rewrite_fnptr_calls(code, f, lt):
    """calls through function pointers the listing wrote as `code` casts: the BREW-side vtables of the extension
       objects, the Image2D wrapper's own slots, the Loader wrapper's fields and read callback, pfnModFreeData,
       a class's function-pointer field (Raster.spanRoutine, FactoryTable.creators)"""
    code = re.sub(r'\(\*\(code \*\)(\w+)\)\(', lambda m: '(*%s)(' % m.group(1) if f.cls and field_by_name(f.cls, m.group(1)) is not None and '(*)' in field_type(field_by_name(f.cls, m.group(1))) else m.group(0), code)
    code = re.sub(r'\(\*\(code \*\)\(\(const int32 \*\)(\w+)->pvt\)\[(\d+)\]\)\s*\(',
                  lambda m: '(*((const %s *)%s->pvt)->%s)(' % (EXT_SLOTS[int(m.group(2))][0], m.group(1), EXT_SLOTS[int(m.group(2))][1]) if int(m.group(2)) in EXT_SLOTS else m.group(0), code)
    code = re.sub(r'\(\*\(code \*\)\*\(uint32 \*\)\(\(const uint8 \*\)(\w+)->pvt \+ (0x48|0x4c)\)\)\s*\(',
                  lambda m: '(*((const Image2DWrapperVtbl *)%s->pvt)->%s)(' % (m.group(1), IMAGE2D_SLOTS[int(m.group(2), 16)]), code)
    code = re.sub(r'\(\*\(code \*\)(\w+)\[4\]\.pvt\)\(\)', r'(*((AEEMod *)\1)->pfnModFreeData)(\1)', code)
    if f.name.startswith('swvLoader_') or f.name == 'swv_Create_Loader':
        al = dict((m.group(1), m.group(2)) for m in re.finditer(r'\buint8 \*(\w+) = \(uint8 \*\)(\w+);', code))
        def wrapper(var): return al.get(var) if var in al else (var if var == 'po' or lt.get(var, '') == 'ISwerveObject *' else None)
        def lo(m):
            t, cast, var, off, store = m.group(1), m.group(2), m.group(3), int(m.group(4), 0), m.group(5)
            obj = wrapper(var)
            if obj is None or off not in LOADER_FIELDS or (not cast and var not in al): return m.group(0)
            name, ft = LOADER_FIELDS[off]
            ref = '((LoaderObject *)%s)->%s' % (obj, name)
            t = re.sub(r'\s+', ' ', t).strip()
            if store or ft is None or t.replace('const ', '') == ft or (name, t) == ('image', 'void *'): return ref + (store or '')
            return '(%s)%s' % (t, ref)
        code = re.sub(r'\*\(((?:const )?[A-Za-z_]\w*(?: \*+?)?)\s?\*\)\(((?:\((?:const )?uint8 \*\))?)(\w+) \+ (0x[0-9a-f]+|\d+)\)(\s*=(?!=))?', lo, code)
        code = re.sub(r'\(void \*\*\)\(((?:\(uint8 \*\))?)(\w+) \+ 0xc\)', lambda m: '(void **)&((LoaderObject *)%s)->image' % wrapper(m.group(2)) if wrapper(m.group(2)) and (m.group(1) or m.group(2) in al) else m.group(0), code)
        code = re.sub(r'\(\*\(code \*\)(\(\(LoaderObject \*\)\w+\)->read)\)', r'(*\1)', code)
        code = re.sub(r'(->read = )\(uint32\)', r'\1', code)
        code = re.sub(r'\n\s*uint8 \*(\w+) = \(uint8 \*\)(\w+);(?=\n)', lambda m: '' if m.group(1) in al and not re.search(r'(?<![\w>.])%s\b' % re.escape(m.group(1)), code.replace(m.group(0), '')) else m.group(0), code)
    def fp(m):
        v, idx, off = m.group(1), m.group(2), int(m.group(3), 0)
        c = class_of(f, v)
        if c is None: return m.group(0)
        o_, fi_, inner_ = field_at(c, off)
        if fi_ is None or '(*)' not in (fi_.ctype or ''): return m.group(0)
        base = '%s->%s' % (v, fi_.name)
        if fi_.count > 1:
            k = inner_ // 4
            base += '[%s]' % (idx if idx and not k else ('%s + %d' % (idx, k) if idx else str(k)))
        return '(*%s)(' % base
    code = re.sub(r'\(\*\*\(code \*\*\)\((\w+) \+ (?:(\w+) \* 4 \+ )?(0x[0-9a-f]+|\d+)\)\)\(', fp, code)
    return code
HAND_VCAST = {('swvRenderer_CollectNode', 's', 0x24): 'Mesh'}   # (function, table, slot): the class the guard before the call proved
def rewrite_virtual_calls(code, f):
    """(*(code *)(*(int32 *)(vt + N) + vt))(obj, args) -> obj->method(args)"""
    code = re.sub(r'\*\(int32 \*\)(\w+)\[0\] \+ \1\[0\]', r'*(int32 *)*(int32 *)\1 + *(int32 *)\1', code)
    code = re.sub(r'\*\*\(int32 \*\*\)(\w+)\b', r'*(int32 *)*(int32 *)\1', code)
    pos = 0
    while True:
        m = re.compile(r'\(\*\(code \*\)\(').search(code, pos)
        if not m: return code
        inner_close = match_paren(code, m.end() - 1)
        inner = code[m.end():inner_close]
        cm_ = re.compile(r'\)\s*\(').match(code, inner_close + 1)   # `))(`, the arguments possibly on the next line
        if not cm_: pos = m.end(); continue
        call_open = cm_.end() - 1
        close = match_paren(code, call_open)
        args = [a.strip() for a in split_args(code[call_open + 1:close])]
        inner_s = re.sub(r'\s+', ' ', inner.strip())
        # forms: `*(int32 *)(VT + N) + VT`, `*(int32 *)VT + VT` with VT a local or `*(int32 *)OBJ` / `*(int32 *)(OBJ + 4)`
        mm = re.match(r'^\*\(int32 \*\)\((.+?) \+ (0x[0-9a-f]+|\d+)\) \+ (.+)$', inner_s) or re.match(r'^\*\(int32 \*\)(\*\(int32 \*\)\(?\w+(?: \+ 4)?\)?|\w+) \+ (.+)$', inner_s)
        fm = re.match(r'^\*\(int32 \*\)(\w+)$', inner_s)   # a function pointer at the object's +0 (LightEntry.shade)
        fcls = (f.cls if fm.group(1) in self_names(f) else class_of(f, fm.group(1))) if fm else None
        if not mm and fm and fcls:
            o_, fi_, in_ = field_at(fcls, 0)
            if fi_ is not None and '(*)' in (fi_.ctype or ''):
                rep = '(*%s->%s)(%s)' % (fm.group(1), fi_.name, ', '.join(args))
                code = code[:m.start()] + rep + code[close + 1:]; pos = m.start() + len(rep); continue
        if not mm: warn('virtual call form', f.name, inner_s); pos = m.end(); continue
        if len(mm.groups()) == 3: vt, slot, vt2 = mm.group(1), int(mm.group(2), 0), mm.group(3)
        else: vt, slot, vt2 = mm.group(1), 0, mm.group(2)
        if vt != vt2: warn('virtual call: two tables', f.name, inner_s); pos = m.end(); continue
        obj = None; which = 'p'
        tm = re.match(r'^\*\(int32 \*\)\((\w+) \+ 4\)$', vt)
        if tm: obj, which = tm.group(1), 's'
        else:
            tm = re.match(r'^\*\(int32 \*\)(\w+)$', vt)
            if tm: obj, which = tm.group(1), 'p'
            elif re.match(r'^\w+$', vt):
                src = vt_source(code, m.start(), vt)
                if src is None: warn('virtual call: no table source', f.name, vt); pos = m.end(); continue
                obj, which = src
        cls = class_of(f, obj) if re.match(r'^\w+$', obj) else None
        if TRACE == f.name: print('---- virtual call', repr(obj), which, hex(slot), cls)
        if cls is None and re.match(r'^\*\((?:uint8|int32|uint32) \*\*\)', obj):   # a field holding the object
            cls = expr_class_raw(re.sub(r'^\*\((?:int32|uint32) \*\*\)', '*(uint8 **)', obj), f)
        if cls is None:
            om = re.match(r'^\(?(\w+) \+ (0x[0-9a-f]+|\d+)\)?$', obj)
            c0 = class_of(f, om.group(1)) if om else None
            if c0:
                o0, fi0, in0 = field_at(c0, int(om.group(2), 0))
                if fi0 is not None and fi0.member and fi0.member in CLASSES and in0 == 0: cls = fi0.member
        if cls is None and not re.match(r'^\w+$', obj): cls = expr_class(obj, f, local_types(f))   # a member object, a field
        if cls is None and re.match(r'^\w+$', obj) and obj in INNER.get(f.name, {}):   # an alias of a member object
            c0, off0 = INNER[f.name][obj]
            o0, fi0, in0 = field_at(c0, off0)
            if fi0 is not None and fi0.member and fi0.member in CLASSES and o0 == 0: cls = fi0.member
        if cls is None and obj.startswith('(RootInterface *)'): cls = 'RootInterface'
        converted = False
        if cls == 'RootInterface' and which == 'p': which = 's'; converted = True   # the variable points at the interface part
        if cls is not None and which == 'p' and has_iface(cls):
            pl = primary_len(cls)
            if pl is not None and slot >= 4 * pl: which, slot = 's', slot - 4 * pl; converted = True
        vcast = HAND_VCAST.get((f.name, which, slot))
        if vcast and (cls is None or is_sub(vcast, cls)): cls = vcast
        else: vcast = None
        if not args: warn('virtual call without arguments', f.name); pos = m.end(); continue
        a0 = strip_casts(args[0]).strip()
        bare = obj.replace('(RootInterface *)', '')
        if which == 's' and not converted and not (a0 == '%s + 4' % bare or a0 == '(%s + 4)' % bare or 'pNative' in a0): warn('virtual call: object mismatch (secondary)', f.name, obj, a0)
        elif (which == 'p' or converted) and strip_parens(a0) != obj and re.sub(r'\s', '', strip_parens(a0)) != re.sub(r'\s', '', obj): warn('virtual call: object mismatch', f.name, obj, a0)
        name = VSLOT.get((cls, which, slot)) if cls else None
        if name is None and cls is not None:   # a slot an ancestor declares
            for a_ in ancestors(cls):
                if (a_, which, slot) in VSLOT: name = VSLOT[(a_, which, slot)]; break
        if name is None and cls is not None:   # a slot of a derived class (the object is more derived than its variable)
            cands = set(VSLOT[(d.name, which, slot)] for d in CLASSES.values() if is_sub(d.name, cls) and (d.name, which, slot) in VSLOT)
            if len(cands) == 1: name = cands.pop()
        if name is None:
            cands = set(v for (cn, w, o), v in VSLOT.items() if w == which and o == slot and v != '~')
            if len(cands) == 1: name = cands.pop()
            elif cls is None and which == 's' and slot == 4: name = 'getType'
            elif cls is None and which == 'p' and slot == 0: name = '~'
            else: warn('virtual call: unnamed slot', f.name, cls, which, hex(slot), sorted(cands)); name = 'slot_%s_%02x' % (which, slot)
        if name == '~':
            flag = args[1].strip() if len(args) > 1 else '1'
            o = obj if cls else '(RootObject *)%s' % paren_if_needed(obj)
            rep = 'delete %s' % o if flag == '1' else ('%s->~RootObject()' % paren_if_needed(o) if flag == '0' else '(%s ? (delete %s, 0) : 0)' % (flag, o))
        else:
            g_ = method_func(cls, name) if cls else None
            if g_ is not None and g_.self_index == 0: cast_call_args(g_, args, f, local_types(f))
            vobj = 'static_cast<%s *>(%s)' % (vcast, paren_if_needed(obj)) if vcast else paren_if_needed(obj)
            rep = '%s->%s(%s)' % (vobj, name, ', '.join(args[1:]))
        code = code[:m.start()] + rep + code[close + 1:]; pos = m.start() + len(rep)

# ---- expression typing
def expr_class_raw(e, f):
    """the class of a raw expression `*(uint8 **)(obj + off)` (the pointer field's class)"""
    m = re.match(r'^\*\((?:const )?\w+ \*(?:const )?\*\)\((\w+) \+ (0x[0-9a-f]+|\d+)\)$', e.strip())
    if not m: return None
    c = class_of(f, m.group(1)) or (f.cls if m.group(1) in self_names(f) else None)
    if not c: return None
    o, fi, inner = field_at(c, int(m.group(2), 0) * var_scale(f, m.group(1)))
    if fi is None or fi.member: return None
    t = (field_type(fi) or '').replace('const ', '').rstrip('* ').strip()
    return t if t in CLASSES else None
CPP2C = None
def expr_class(e, f, lt):
    """the class an expression's pointer is of (None when not an object pointer)"""
    e = e.strip()
    try: e = strip_parens(e)
    except ValueError: return None
    cm = CAST.match(e)
    if cm:
        t = cm.group(0).strip('() ').replace('const ', '').rstrip('* ').strip()
        if t in CLASSES: return t
        return expr_class(e[cm.end():], f, lt)
    if re.match(r'^(\w+)$', e):
        c = class_of(f, e)
        if c is None and f.cls and e not in lt and e not in ('this', 'NULL'):
            fi = field_by_name(f.cls, e)
            if fi is not None and not fi.member:
                t = fi.ctype.replace('const ', '').rstrip('* ').strip()
                if t in CLASSES and fi.ctype.endswith('*'): return t
        if c is None and e == 'this': return f.cls
        return c
    m = re.match(r'^((?:\w+::)*\w+)\s*\(', e)
    if m and match_paren(e, m.end() - 1) == len(e) - 1:
        global CPP2C
        if CPP2C is None: CPP2C = dict((cpp_name(g), g.name) for g in FUNCS.values() if g.kind != 'drop')
        n = m.group(1)
        if n in RETCLASS: return RETCLASS[n]
        if n in CPP2C and CPP2C[n] in RETCLASS: return RETCLASS[CPP2C[n]]
        return None
    m = re.match(r'^(?:static_cast<(\w+) \*>)\(', e)
    if m: return m.group(1)
    m = re.match(r'^([\w\->.\[\]]+)->(\w+)$', e) or re.match(r'^([\w\->.\[\]]+)\.(\w+)$', e)
    if m:
        bc = expr_class(m.group(1), f, lt) if '->' in e[len(m.group(1)):len(m.group(1)) + 2] else expr_value_class(m.group(1), f, lt)
        if bc:
            fi = field_by_name(bc, m.group(2))
            if fi is not None and not fi.member:
                t = fi.ctype.replace('const ', '').rstrip('* ').strip()
                if t in CLASSES and fi.ctype.endswith('*'): return t
        return None
    m = re.match(r'^&([\w\->.\[\]]+)$', e)
    if m: return expr_value_class(m.group(1), f, lt)
    m = re.match(r'^(.+?)->(\w+)\((.*)\)$', e)
    if m and match_paren(e, e.index('(', m.start(2))) == len(e) - 1:
        bc = expr_class(m.group(1), f, lt)
        if bc is None and f.cls and m.group(1) == 'this': bc = f.cls
        if bc:
            g = method_func(bc, m.group(2))
            if g and g.name in RETCLASS: return RETCLASS[g.name]
    m = re.match(r'^(\w+)\((.*)\)$', e)   # a method of this
    if m and f.cls and match_paren(e, m.start(2) - 1) == len(e) - 1:
        g = method_func(f.cls, m.group(1))
        if g and g.name in RETCLASS: return RETCLASS[g.name]
    return None
def expr_value_class(e, f, lt):
    """the class of an object (not a pointer) expression: `obj->member`, `member`"""
    m = re.match(r'^([\w\->.\[\]]+)->(\w+)$', e.strip())
    if m:
        bc = expr_class(m.group(1), f, lt)
        if bc:
            fi = field_by_name(bc, m.group(2))
            if fi is not None and fi.member: return fi.member
        return None
    m = re.match(r'^(\w+)$', e.strip())
    if m and f.cls:
        fi = field_by_name(f.cls, m.group(1))
        if fi is not None and fi.member: return fi.member
    return None

# ---- raw field accesses
def shadowed(f, name, lt):
    """a member name also a local or a parameter of f: needs this->"""
    return (lt is not None and name in lt) or any(n_ == name for t_, n_ in f.params)
def field_ref(objexpr, cname, off, f, width, is_self, lt=None, sub=False):
    """`*(T *)(obj + off)` of a class -> the member expression, or None when the offset has no field"""
    o, fi, inner = field_at(cname, off)
    if fi is None: return None
    base = '' if is_self else objexpr + '->'
    if is_self and not sub and shadowed(f, fi.name, lt): base = 'this->'   # shadowed by a local / parameter
    if fi.member:
        if inner == 0 and width == 4 and fi.count == 1 and (CLASSES[fi.member].table or has_iface(fi.member)): return None   # the member's own vtable word
        mo = fi.off
        if fi.count > 1:
            msz = CLASSES[fi.member].size or 4
            idx = inner // msz; inner = inner % msz
            sub = field_ref('', fi.member, inner, f, width, True, sub=True)
            if sub is None: return None
            return '%s%s[%d].%s' % (base, fi.name, idx, sub)
        sub = field_ref('', fi.member, inner, f, width, True, sub=True)
        if sub is None: return None
        return '%s%s.%s' % (base, fi.name, sub)
    def struct_field(pf, at):   # a C struct-typed field: the struct's own field at the offset
        st = STRUCTS.get((pf.ctype or '').replace('const ', '').strip()) if pf.ctype and not pf.ctype.endswith('*') else None
        if st is None: return None
        for fl in st['fields']:
            if fl.offset == at and not fl.dims: return '%s%s.%s' % (base, pf.name, fl.name)
        return None
    if fi.sub and fi.parent is not None:   # a byte of a word, or a field of a struct-typed field
        return struct_field(fi.parent, off - fi.parent.off) or '((uint8 *)&%s%s)[%d]' % (base, fi.parent.name, off - fi.parent.off)
    if inner and fi.count == 1 and struct_field(fi, inner): return struct_field(fi, inner)
    if inner == 0 and fi.count == 1: return '%s%s' % (base, fi.name)
    es = elem_size(fi.ctype)
    if fi.count > 1 and inner % es == 0: return '%s%s[%d]' % (base, fi.name, inner // es)
    if inner and fi.count == 1 and width < es: return '((uint8 *)&%s%s)[%d]' % (base, fi.name, inner)
    return None
STRUCT_CLASS = dict((c.struct, c.name) for c in CLASSES.values() if c.struct)
def fix_word_steps(code, f, lt):
    """a Vec3 / Matrix4 pointer the listing steps in words (`v + 3`, `m + 12`; not `v + i * 0xc`): the step on
       its floats, `(float *)v + 3` (the C++ types the pointer by its struct, so a bare step would be in structs)"""
    def rep(m):
        v, op, n = m.group(1), m.group(2), m.group(3)
        t = expr_type(v, f, lt)
        if TRACE == f.name: print('---- fix_word_steps', m.group(0), t, lt.get(v), CLASSOF.get((f.name, v)))
        if t is None or t.count('*') != 1 or t.replace('const ', '').strip() not in ('Vec3 *', 'Matrix4 *'): return m.group(0)
        return '(%sfloat *)%s %s %s' % ('const ' if t.startswith('const ') else '', v, op, n)
    return re.sub(r'(?<![\w>.\]&*)])(\w+) ([-+]) (0x[0-9a-f]+|\d+)\b(?! \*)', rep, code)
def fix_struct_arith(code, f):
    """a pointer the listing stepped in bytes, now typed to its element: steps in elements"""
    cands = [(m.group(1), m.group(2)) for m in re.finditer(r'^\s+(?:const )?([A-Z]\w*) \*(\w+)(?: =|;)', code, re.M)]
    for i, (t, n) in enumerate(f.params):
        ot = own_param_type(f, i) or ''
        if ot.endswith('*') and ot.count('*') == 1: cands.append((ot.replace('const ', '').rstrip('* ').strip(), n))
    for v, t in getattr(f, 'retype', {}).items():
        if t.endswith('*') and t.count('*') == 1: cands.append((t.replace('const ', '').rstrip('* ').strip(), v))
    for c, v in cands:
        if c not in CLASSES or CLASSES[c].table or has_iface(c) or not CLASSES[c].size or CLASSES[c].size <= 4: continue
        sz = CLASSES[c].size
        code = re.sub(r'(?<![\w>.])(?:\(uint8 \*\))?%s ([-+]) (\w+) \* (?:%d|0x%x)\b' % (re.escape(v), sz, sz), r'%s \1 \2' % v, code)
        code = re.sub(r'(?<![\w>.])(?:\(uint8 \*\))?%s ([-+]) (?:%d|0x%x)\b(?! \*)' % (re.escape(v), sz, sz), r'%s \1 1' % v, code)
    return code
def rewrite_struct_fields(code, f, lt):
    """`obj->name` written with the C struct's field names (a struct-typed parameter): the class's fields, which may
       lie inside a member object (KeyframeSequence.keyframes -> keyframeArray.items)"""
    selfs = self_names(f)
    vars_ = {}
    for v, t in list(lt.items()) + [(n, t) for t, n in f.params]:
        st = t.replace('const ', '').rstrip('* ').strip()
        c = class_of(f, v) or (f.cls if v in selfs else None) or STRUCT_CLASS.get(st)
        if c and CLASSES[c].struct == st and st in STRUCTS: vars_[v] = c
    if not vars_: return code
    def rep(m):
        amp, v, name, idx = m.group(1), m.group(2), m.group(3), m.group(4)
        c = vars_[v]
        cf = field_by_name(c, name)
        if cf is not None and not (idx and cf.member): return m.group(0)
        fl = next((x for x in STRUCTS[CLASSES[c].struct]['fields'] if x.name == name), None)
        if fl is None or fl.offset is None: return m.group(0)
        es = elem_size(fl.type)
        is_self = v in selfs
        if idx and not fl.dims:   # p->field[k]: the k-th element the pointer field points at
            r = field_ref(v, c, fl.offset, f, 4, is_self, lt)
            if r is None: return m.group(0)
            ft = cpp_type(fl.type); rt = expr_type(r, f, lt)
            if ft.endswith('*') and rt is not None and rt.endswith('*') and ft.replace('const ', '') != rt.replace('const ', ''): r = '((%s)%s)' % (ft, r)
            return '%s%s[%s]' % (amp, r, idx)
        off = fl.offset + (int(idx, 0) * es if idx else 0)
        if amp and not idx:
            r = addr_ref(c, off)
            if r is None: return m.group(0)
            return '%s%s%s' % ('' if r[0] else '&', '' if is_self else v + '->', r[1])
        r = field_ref(v, c, off, f, es, is_self, lt)
        if r is None: return m.group(0)
        ft = cpp_type(fl.type); rt = expr_type(r, f, lt)
        if ft.endswith('*') and rt is not None and rt.endswith('*') and ft.replace('const ', '') != rt.replace('const ', ''): r = '((%s)%s)' % (ft, r)
        return r
    pat = r'(&?)\b(%s)->(\w+)(?:\[(0x[0-9a-f]+|\d+)\])?' % '|'.join(re.escape(v) for v in vars_)
    return re.sub(pat, rep, code)
def _norm(t): return re.sub(r'\bconst\b|\s', '', t)
def whole_cast(e):
    """whether e is one static_cast<...>(...) and nothing more"""
    m = re.match(r'^static_cast<[^<>]+>\(', e)
    if not m: return False
    try: return match_paren(e, m.end() - 1) == len(e) - 1
    except Exception: return False
def split_ternary(e):
    """(condition, true, false) of a top-level `c ? a : b`, else None"""
    depth = 0; q = None
    for i, ch in enumerate(e):
        if ch in '([': depth += 1
        elif ch in ')]': depth -= 1
        elif depth == 0 and q is None and e.startswith(' ? ', i): q = i
        elif depth == 0 and q is not None and e.startswith(' : ', i): return e[:q], e[q + 3:i], e[i + 3:]
    return None
def fix_compare_casts(code, f, lt):
    """`p == (uint32)q`, `p != q` with p a pointer and q another pointer type or a word: q cast to p's type"""
    def norm(t): return re.sub(r'\bconst\b|\s', '', t)
    def rep(m):
        a, op, cast, b = m.group(1), m.group(2), m.group(3), m.group(4)
        ta = expr_type(a, f, lt); tb = expr_type(b, f, lt)
        if ta is not None and '(*)' in ta and cast: return '%s %s %s' % (a, op, b)   # a routine compared with a function pointer
        if ta is None or not ta.endswith('*'): return m.group(0)
        if cast:
            if tb is not None and norm(tb) == norm(ta): return '%s %s %s' % (a, op, b)
            return '%s %s (%s)%s' % (a, op, ta, b)
        if tb is None or norm(tb) == norm(ta): return m.group(0)
        if tb.endswith('*') or tb in INT_TYPES:
            ca, cb = norm(ta).rstrip('*'), norm(tb).rstrip('*')
            if ca in CLASSES and cb in CLASSES and (is_sub(cb, ca) or is_sub(ca, cb)): return m.group(0)
            return '%s %s (%s)%s' % (a, op, ta, b)
        return m.group(0)
    return re.sub(r'(?<![\w>.)*&])([\w\->.\[\]]+) (==|!=|<=|>=|<|>) (\((?:uint32|int32)\))?((?:swv::)?[\w\->.\[\]]+)\b(?!\s*[\[(])', rep, code)
def fix_member_index(code, f, lt):
    """`(x->p)[k]`: a word of the object a pointer member points at -> its field"""
    selfs = self_names(f)
    def rep(m):
        e, k = m.group(1), int(m.group(2), 0)
        te = re.sub(r'^(?:%s)->' % '|'.join(re.escape(x) for x in selfs), 'this->', e) if selfs and f.cls else e
        t = expr_type(te, f, lt)
        if t is None or not t.endswith('*'): return m.group(0)
        c = t.replace('const ', '').rstrip('* ').strip()
        if c not in CLASSES: return m.group(0)
        r = field_ref(e, c, k * 4, f, 4, False, lt)
        return r if r is not None else m.group(0)
    return re.sub(r'\(((?:this|\w+)->\w+)\)\[(0x[0-9a-f]+|\d+)\]', rep, code)
ELEM_TYPE = {'DoublewordArray': None, 'ByteArray': None, 'HalfwordArray': 'uint16', 'ReferencedFlagArray': 'uint32', 'WordArray': 'int32',
             'IntArray': 'int32', 'FixedArray': 'int32', 'Graphics3DLightArray': 'Light *', 'MorphTargetArray': 'VertexBuffer *',
             'AlignmentNodeArray': 'Node *', 'ReferenceArray': 'RootObject *', 'CleanupFrameArray': 'CleanupFrame *', 'SkinBoneArray': 'SwvSkinBone',
             'Graphics3DLightTransformArray': 'Matrix4', 'RenderList': None, 'UserParameterArray': None}   # the items of the word / struct arrays
def elem_type(arr):
    """the C++ type of a typed array's elements (ELEM_TYPE, the class of XArray's X pointers, the struct X of an inline array)"""
    if arr in ELEM_TYPE: return ELEM_TYPE[arr]
    ec = elem_class(arr)
    if ec: return ec + ' *'
    for suf in ('Array', 'Table', 'List', 'Stack'):
        if arr.endswith(suf) and arr[:-len(suf)] in CLASSES: return arr[:-len(suf)]
    return None
def retype_access(r, t, cname, off):
    """a pointer field read through another pointer type (`*(int32 **)(obj + off)`): the cast the listing had; the items of a
       typed array read as pointers: the elements' type"""
    o, fi, inner, owner = leaf_field(cname, off)
    if fi is None or inner != 0 or fi.count > 1: return r
    ft = field_type(fi); tt = cpp_type(t)
    if not ft.endswith('*') or not tt.endswith('*'): return r
    n_f = re.sub(r'\bconst\b|\s', '', ft); n_t = re.sub(r'\bconst\b|\s', '', tt)
    if n_f == n_t: return r
    if fi.name == 'items' and o == 'Array':
        et = elem_type(owner)
        if et and et.endswith('*') and tt.count('*') >= 2: return '((%s *)%s)' % (et, r)
        if et and not et.endswith('*') and et in ('int32', 'uint32', 'int16', 'uint16', 'float') and tt.count('*') == 1 and elem_size(tt.rstrip('* ').replace('const ', '').strip()) == elem_size(et):
            return '((%s%s *)%s)' % ('const ' if tt.startswith('const ') else '', et, r)
    if n_f not in ('uint8*', 'void*', 'int32*', 'uint32*') or n_t in ('uint8*', 'void*'): return r   # the field's own type says more
    return '((%s)%s)' % (tt, r)
def leaf_field(cname, off):
    """the innermost (owner, field, inner offset, field's class) at an offset, through the member objects"""
    o, fi, inner = field_at(cname, off)
    if fi is None: return None, None, None, cname
    if fi.member:
        msz = CLASSES[fi.member].size or 4
        return leaf_field(fi.member, inner % msz if fi.count > 1 else inner)
    return o, fi, inner, cname
def item_local_types(code, f, lt):
    """locals assigned the items of a typed array (and nothing else): the elements' pointer type"""
    out = {}
    params = set(n for t, n in f.params)
    for v in set(re.findall(r'^\s*(\w+) = \(\([\w \*]+?\)[\w\->.]+\.items\)', code, re.M)):
        if v in params or not lt.get(v, '').endswith('*'): continue
        ts = set(re.findall(r'^\s*%s = \(\(([\w \*]+?) \*\)[\w\->.]+\.items\)(?: \+ [^;]+)?;' % re.escape(v), code, re.M))
        n_all = len(re.findall(r'^\s*%s = ' % re.escape(v), code, re.M))
        n_items = len(re.findall(r'^\s*%s = \(\([\w \*]+?\)[\w\->.]+\.items\)' % re.escape(v), code, re.M))
        if len(ts) == 1 and n_all == n_items: out[v] = ts.pop() + ' *'
    plain = re.sub(r'\*\([^()]*\*\)\(&([\w\->.]+)\)', r'\1', code)
    for v, src in re.findall(r'^\s*(\w+) = ((?:this->)?items|[\w\->.]+->items);', plain, re.M):
        if v in params or v in out or not lt.get(v, '').endswith('*'): continue
        if len(re.findall(r'^\s*%s = ' % re.escape(v), code, re.M)) != 1: continue
        ac = f.cls if src in ('items', 'this->items') else (expr_type(src[:-7], f, lt) or '').replace('const ', '').rstrip('* ').strip()
        et = elem_type(ac) if ac in CLASSES else None
        if et and et.endswith('*'): out[v] = et + '*'
    return out
GENERIC_PTRS = set(['uint8*', 'void*', 'int32*', 'uint32*', 'uint16*', 'uint8**', 'void**', 'int32**', 'uint32**'])
def retype_locals(code, f, lt):
    """a local the listing typed as a byte / word pointer that only ever holds one other pointer type (a class, a float
       array): that type; a local still used with byte arithmetic keeps its type"""
    out = {}
    params = set(n for t, n in f.params)
    for v, t in lt.items():
        if v in params or v in getattr(f, 'retype', {}) or _norm(t) not in GENERIC_PTRS or class_of(f, v): continue
        indexed = re.search(r'(?<![\w>.])%s(?: ([-+]) |\[)' % re.escape(v), code) or re.search(r'[-+] %s\b' % re.escape(v), code)
        rhss = re.findall(r'(?<![\w>.(*])%s = ([^;{}\n]+);' % re.escape(v), code) + re.findall(r'\(%s = ([^;{}()]+)\)' % re.escape(v), code)
        if TRACE == f.name: print('---- retype_locals', v, t, rhss, 'indexed' if indexed else '')
        if not rhss: continue
        types = set(); ok = True
        for r in rhss:
            r = r.strip(); tern = split_ternary(r)
            for b in ([tern[1], tern[2]] if tern else [r]):
                b = b.strip()
                if b in ('NULL', '0') or re.match(r'^%s\b' % re.escape(v), b): continue
                cb = CAST.match(b)
                if cb and _norm(cb.group(0).strip('() ')) in GENERIC_PTRS: b = strip_casts(b).strip()   # the listing's byte view
                bt = expr_type(b, f, lt)
                if bt is None: ok = False; break
                types.add(bt)
            if not ok: break
        if not ok or len(types) != 1: continue
        nt = types.pop()
        if not nt.endswith('*') or _norm(nt) in GENERIC_PTRS or '(*)' in nt or re.match(r'^const\w', nt): continue
        if t.count('*') != nt.count('*'): continue
        if indexed and t.count('*') == 1 and elem_size(t.replace('const ', '').rstrip('* ').strip()) != elem_size(nt.replace('const ', '').rstrip('* ').strip()): continue
        if t.startswith('const ') and not nt.startswith('const '): nt = 'const ' + nt
        if indexed and nt.replace('const ', '') in ('Vec3 *', 'Matrix4 *'): nt = ('const ' if nt.startswith('const ') else '') + 'float *'   # its floats
        out[v] = nt
    return out
def rewrite_fields(code, f, lt):
    """*(T *)(obj + off), words[n], obj[n] -> the named fields of the object's class"""
    selfs = self_names(f)
    al = aliases_of(f)
    def objinfo(v):
        """(class, scale, is_self, base expression) of a pointer variable / alias / postfix expression"""
        if v in al:
            base, sz, t = al[v]; return (class_of(f, base), sz, base in selfs, base)
        if re.match(r'^\w+$', v):
            c = class_of(f, v)
            if c is None:
                c = expr_class(v, f, lt)   # a pointer field of this
                if c is None: return None
            return (c, var_scale(f, v, lt), v in selfs, v)
        c = expr_class(v, f, lt)
        if c is None: return None
        return (c, 1, False, v)
    changed = True; rounds = 0
    while changed and rounds < 6:
        changed = False; rounds += 1
        global DEBUG_GUARDS
        DEBUG_GUARDS = TRACE == f.name
        guards = guard_spans(code)
        if TRACE == f.name: print('---- guards', [(gs, ge, gc) for gs, ge, gc in guards], 'types', len(type_class()), re.findall(r'if \(([^{\n]*?)\) \{', code)[:6], type_class().get('0x18'), [k for k in type_class() if 'DEPTH' in k or k in ('0x18', '24')])
        def acc(m):
            nonlocal changed
            t, cast, v, off = m.group(1), m.group(2), m.group(3), int(m.group(4), 0)
            info = objinfo(v)
            if info is None: return m.group(0)
            c, sc, is_self, base = info
            if cast: sc = 1
            r = field_ref(base, c, off * sc, f, elem_size(t), is_self, lt)
            if r is None and v not in al:
                d = downcast_owner(c, off * sc)
                if d is None:   # the innermost getType guard around the access
                    for gs, ge, gc in guards:
                        if gs <= m.start() < ge and is_sub(gc, c) and field_at(gc, off * sc)[1] is not None: d = gc
                if d is None: d = HAND_DOWNCAST.get((f.name, off * sc))
                if d is not None:
                    r = field_ref('static_cast<%s *>(%s)' % (d, 'this' if is_self else base), d, off * sc, f, elem_size(t), False, lt)
                    if r is not None: c = d   # the subclass's field: cast and stepped like any other below
            if r is None:
                if v in al: return m.group(0)
                if off * sc in (0, 4) and elem_size(t) == 4 and (CLASSES[c].table or has_iface(c) or any(CLASSES[a].table for a in ancestors(c))): return m.group(0)
                o_, fi_, inner_ = field_at(c, off * sc)
                if fi_ is not None and fi_.member and inner_ == 0 and elem_size(t) == 4: return m.group(0)   # a member object's vtable word
                UNRESOLVED.append((f.name, c, hex(off * sc)))
                return '*(%s *)((uint8 *)%s + 0x%x)' % (t, v, off * sc) if not is_self else '*(%s *)((uint8 *)this + 0x%x)' % (t, off * sc)
            changed = True
            if re.match(r'\s*(?:=(?!=)|[-+|&^]=)', code[m.end():]):   # a store: the value is cast, not the field
                if re.match(r'\s*[-+]=', code[m.end():]) and re.match(r'^(?:u?int32|uint|int)$', t.strip()):
                    o_, fi_, inner_, own_ = leaf_field(c, off * sc)
                    if fi_ is not None and inner_ == 0 and fi_.count == 1 and field_type(fi_).endswith('*') and re.sub(r'\bconst\b|\s', '', field_type(fi_)) not in ('uint8*', 'int8*', 'void*'):
                        return '(uint8 *&)' + r   # a pointer field stepped in bytes by the listing (byte_steps writes it out)
                return r
            if re.match(r'^(?:u?int32|uint|int)$', t.strip()) and (re.match(r' [-+*] ', code[m.end():m.end() + 3]) or code[max(0, m.start() - 3):m.start()] in (' + ', ' - ')):
                o_, fi_, inner_, own_ = leaf_field(c, off * sc)
                if fi_ is not None and inner_ == 0 and fi_.count == 1 and field_type(fi_).endswith('*') and re.sub(r'\bconst\b|\s', '', field_type(fi_)) not in ('uint8*', 'int8*', 'void*'):
                    return '(uint8 *)' + r   # a pointer field in the listing's word arithmetic: byte arithmetic, as the listing meant it
            if t.strip().endswith('*') and re.match(r' [-+] (?:0x[0-9a-f]+|\d+)\b', code[m.end():m.end() + 14]):   # a struct pointer stepped in the listing's units
                o_, fi_, inner_, own_ = leaf_field(c, off * sc)
                ft_ = field_type(fi_) if fi_ is not None else ''
                if fi_ is not None and inner_ == 0 and fi_.count == 1 and ft_.endswith('*') and ft_.replace('const ', '').rstrip('* ').strip() in CLASSES and _norm(ft_) != _norm(t):
                    return '(%s)%s' % (re.sub(r'\s+', ' ', t.strip()), r)   # the listing's cast kept: the step is in its units (struct_steps names the field)
            return retype_access(r, t, c, off * sc)
        code = re.sub(r'\*\(((?:const )?[A-Za-z_]\w*(?: \*+?)?)\s?\*\)\(((?:\((?:const )?uint8 \*\))?)([\w\->.\[\]]+(?:\(\))?) \+ (0x[0-9a-f]+|\d+)\)', acc, code)
        def acc_stride(m):
            nonlocal changed
            t, arr, i, stride, off = m.group(1), m.group(2), m.group(3), int(m.group(4), 0), int(m.group(5) or '0', 0)
            at = expr_type(arr, f, lt)
            ac = (at or '').replace('const ', '').rstrip('* ').strip()
            if ac not in CLASSES: return m.group(0)
            et = elem_type(ac)
            if not et or et not in CLASSES or (CLASSES[et].size or 0) != stride: return m.group(0)
            r = field_ref('', et, off, f, elem_size(t), True, sub=True)
            if r is None: return m.group(0)
            changed = True; return '((%s *)%s.items)[%s].%s' % (et, arr, i, r)
        code = re.sub(r'\*\(((?:const )?[A-Za-z_]\w*(?: \*+?)?)\s?\*\)\(([\w\->.]+)\.items \+ (\w+) \* (0x[0-9a-f]+|\d+)(?: \+ (0x[0-9a-f]+|\d+))?\)', acc_stride, code)
        def acc_items(m):
            nonlocal changed
            t, base, cls, off = m.group(1), m.group(2), m.group(3), int(m.group(4), 0)
            if cls not in CLASSES: return m.group(0)
            r = field_ref(base, cls, off, f, elem_size(t), False, lt)
            if r is None: return m.group(0)
            changed = True; return r
        code = re.sub(r'\*\(((?:const )?[A-Za-z_]\w*(?: \*+?)?)\s?\*\)\((\(\(\((?:const )?(\w+) \* ?\*\)[\w\->.]+\)\)\[[^\[\]]+\]) \+ (0x[0-9a-f]+|\d+)\)', acc_items, code)
        def acc0(m):
            nonlocal changed
            t, v = m.group(1), m.group(2)
            info = objinfo(v)
            if info is None: return m.group(0)
            c, sc, is_self, base = info
            if elem_size(t) == 4 and t.endswith(('int32', 'uint32')) and (CLASSES[c].table or has_iface(c) or any(CLASSES[a].table for a in ancestors(c))): return m.group(0)   # the vtable word
            r = field_ref(base, c, 0, f, elem_size(t), is_self, lt)
            if r is None: return m.group(0)
            changed = True; return r
        code = re.sub(r'\*\(((?:const )?[A-Za-z_]\w*(?: \*+?)?)\s?\*\)(\w+)\b(?!\s*[\[(])', acc0, code)
        def idx(m):
            nonlocal changed
            v, i = m.group(1), int(m.group(2), 0)
            info = objinfo(v)
            if info is None: return m.group(0)
            c, sc, is_self, base = info
            if v in al: width = sc
            else:
                t = lt.get(v, 'uint8 *').replace('const ', '').rstrip('* ').strip(); width = elem_size(t)
            r = field_ref(base, c, i * sc, f, width, is_self, lt)
            if r is None:
                if v in al: return m.group(0)
                UNRESOLVED.append((f.name, c, hex(i * sc)))
                return '((uint8 *)%s)[0x%x]' % ('this' if is_self else v, i * sc) if width == 1 else m.group(0)
            changed = True; return r
        code = re.sub(r'(?<![\w>.\]])(\w+)\[(0x[0-9a-f]+|\d+)\]', idx, code)
        def idxv(m):
            nonlocal changed
            v, var, i = m.group(1), m.group(2), int(m.group(3), 0)
            info = objinfo(v)
            if info is None: return m.group(0)
            c, sc, is_self, base = info
            o, fi, inner = field_at(c, i * sc)
            if fi is None or inner != 0 or fi.count < 2: return m.group(0)
            changed = True
            return '%s%s[%s]' % ('' if is_self else base + '->', fi.name, var)
        code = re.sub(r'(?<![\w>.\]])(\w+)\[(\w+) \+ (0x[0-9a-f]+|\d+)\]', idxv, code)
        code = re.sub(r'(?<![\w>.\]])(\w+)\[(0x[0-9a-f]+|\d+) \+ (\w+)\]', lambda m: idxv(type('M', (), {'group': lambda self, i, m=m: (m.group(0), m.group(1), m.group(3), m.group(2))[i]})()), code)
        def castidx(m):
            nonlocal changed
            t, v, i = m.group(1), m.group(2), int(m.group(3), 0)
            info = objinfo(v)
            if info is None: return m.group(0)
            c, sc, is_self, base = info
            r = field_ref(base, c, i * elem_size(t), f, elem_size(t), is_self, lt)
            if r is None: return m.group(0)
            changed = True; return r
        code = re.sub(r'\(\(((?:const )?[A-Za-z_]\w*(?: \*+?)?)\s?\*\)(\w+)\)\[(0x[0-9a-f]+|\d+)\]', castidx, code)
        def idxvar(m):   # obj[i] / ((T *)obj)[i] with a variable index: an array field at the object's start
            nonlocal changed
            v, var = m.group(1), m.group(2)
            info = objinfo(v)
            if info is None: return m.group(0)
            c, sc, is_self, base = info
            o, fi, inner = field_at(c, 0)
            if fi is None or fi.count < 2 or fi.member or elem_size(fi.ctype) != (sc if v in al else 4): return m.group(0)
            changed = True
            return '%s%s[%s]' % ('' if is_self else base + '->', fi.name, var)
        code = re.sub(r'(?<![\w>.\]])(\w+)\[([A-Za-z_]\w*)\]', idxvar, code)
        code = re.sub(r'\(\((?:const )?[\w ]+?\*+\)(\w+)\)\[([^\[\]]+)\]', idxvar, code)
        def accv(m):   # *(T *)(obj + off + i * S): an array field indexed by a variable
            nonlocal changed
            t, v, off, var, step = m.group(1), m.group(2), int(m.group(3), 0), m.group(4), int(m.group(5), 0)
            info = objinfo(v)
            if info is None: return m.group(0)
            c, sc, is_self, base = info
            if sc != 1: return m.group(0)
            o, fi, inner = field_at(c, off)
            if fi is None or inner != 0 or fi.count < 2 or fi.member or elem_size(fi.ctype) != step or elem_size(t) != step: return m.group(0)
            changed = True
            return '%s%s[%s]' % ('' if is_self else base + '->', fi.name, var)
        code = re.sub(r'\*\(((?:const )?[A-Za-z_]\w*(?: \*+?)?)\s?\*\)\((\w+) \+ (0x[0-9a-f]+|\d+) \+ (\w+) \* (\d+|0x[0-9a-f]+)\)', accv, code)
        code = re.sub(r'\*\(((?:const )?[A-Za-z_]\w*(?: \*+?)?)\s?\*\)\((\w+) \+ (\w+) \* (\d+|0x[0-9a-f]+) \+ (0x[0-9a-f]+|\d+)\)',
                      lambda m: accv(type('M', (), {'group': lambda self, i, m=m: (m.group(0), m.group(1), m.group(2), m.group(5), m.group(3), m.group(4))[i]})()), code)
        # `obj + off` as an address: &obj->field, or the member itself when the field is an object
        def addr(m):
            nonlocal changed
            cast, v, off = m.group(1), m.group(2), int(m.group(3), 0)
            info = objinfo(v)
            if info is None: return m.group(0)
            c, sc, is_self, base = info
            if cast: sc = 1
            if off * sc == 4 and has_iface(c): return m.group(0)   # the RootInterface part: handled by the call rewriting
            r = addr_ref(c, off * sc)
            if r is None:
                if v in al or sc != 1 or off == 0: return m.group(0)
                UNRESOLVED.append((f.name, c, hex(off)))
                return m.group(0) if cast or is_self else '(uint8 *)%s + 0x%x' % (v, off)   # byte arithmetic, as the listing meant it
            changed = True
            rep_ = '%s%s%s' % ('' if r[0] else '&', ('this->' if shadowed(f, r[1].split('.')[0].split('[')[0], lt) else '') if is_self else base + '->', r[1])
            if rep_.startswith('&') and code[m.end():m.end() + 3] in (' + ', ' - '):   # a scalar field's address stepped on in bytes
                fo_, fi_, fin_ = field_at(c, off * sc)
                if fi_ is not None and not fi_.member and (fi_.ctype or '').replace('const ', '').strip() not in CLASSES: rep_ = '(uint8 *)' + rep_
            return rep_
        if changed: continue   # the dereferences first: `*(T *)(obj->field + off)` is a field access, not an address
        code = re.sub(r'(?<![\w>.\])])((?:\((?:const )?uint8 \*\))?)([\w\->.\[\]]+(?:\(\))?) \+ (0x[0-9a-f]+|\d+)\b(?! \*)', addr, code)   # not after a cast: its units
    return code
UNRESOLVED = []
HAND_DOWNCAST = {('swvObject3D_AnimateValue', 0x34): 'Background', ('swvObject3D_AnimateValue', 0x38): 'Background'}   # (function, offset) -> class
TYPE_CLASS = None
DEBUG_GUARDS = False
def type_class():
    """SWVT value / name -> the class whose getType returns it"""
    global TYPE_CLASS
    if TYPE_CLASS is None:
        TYPE_CLASS = {}
        for g in FUNCS.values():
            if g.cls and g.method in ('getType', 'imageType'):
                mm = re.search(r'\breturn (SWVT_\w+|0x[0-9a-f]+|\d+);', CODE[g.name])
                if mm:
                    val = mm.group(1); TYPE_CLASS[val] = g.cls
                    for k, nme in TYPENAMES.items():
                        if nme == val: TYPE_CLASS[hex(k)] = g.cls; TYPE_CLASS[str(k)] = g.cls
    return TYPE_CLASS
def guard_spans(code):
    """[(start, end, class)] of the `if (x->getType() == SWVT_Y ...) {` blocks (the object is a Y inside), also through
       a variable (`kind = x->getType(); if (kind == A || kind == B) {`: the common class of A and B)"""
    spans = []
    kinds = set(re.findall(r'\b(\w+) = [\w\->.()]+->(?:getType|imageType)\(\);', code))
    subj = r'(?:[\w\->.()]+->(?:getType|imageType)\(\)%s)' % (('|' + '|'.join(re.escape(k) for k in kinds)) if kinds else '')
    for m in re.finditer(r'if \(([^{\n]*?\b%s == (?:SWVT_\w+|0x[0-9a-f]+|\d+)\b[^{\n]*?)\) \{' % subj, code):
        cond = m.group(1)
        if '&&' in cond or '!=' in cond: continue
        vals = re.findall(r'%s == (SWVT_\w+|0x[0-9a-f]+|\d+)\b' % subj, cond)
        if not vals or len(vals) != cond.count('=='): continue
        cls = None
        for v in vals:
            c = type_class().get(v)
            if c is None: cls = None; break
            cls = c if cls is None else meet_class(cls, c)
        if cls is None: continue
        depth = 0; end = None
        for i in range(m.end() - 1, len(code)):
            if code[i] == '{': depth += 1
            elif code[i] == '}':
                depth -= 1
                if depth == 0: end = i; break
        if end is None: continue
        spans.append((m.end(), end, cls))
    return spans
def downcast_owner(cname, off):
    """the one derived class of cname whose layout has a field at off (None when none or several unrelated)"""
    if cname is None or cname in HAND_LAYOUT: return None
    cands = [d for d in CLASSES if d != cname and is_sub(d, cname) and field_at(d, off)[1] is not None]
    cands = [d for d in cands if not any(a in cands for a in ancestors(d))]   # the most-base owners
    return cands[0] if len(cands) == 1 else None
def addr_ref(cname, off):
    """`obj + off` as an address inside a class: (decays, member expression), descending into member objects
       (`segment.end`, `texture[1]`); decays = a whole array, no & needed"""
    o, fi, inner = field_at(cname, off)
    if fi is None: return None
    if fi.member:
        msz = CLASSES[fi.member].size or 4
        if fi.count > 1:
            idx = inner // msz; inner = inner % msz; name = '%s[%d]' % (fi.name, idx)
        else: name = fi.name
        if inner == 0: return (False, name)
        sub = addr_ref(fi.member, inner)
        return None if sub is None else (sub[0], '%s.%s' % (name, sub[1]))
    if inner == 0: return (fi.count > 1, fi.name)
    if fi.count > 1 and inner % elem_size(fi.ctype) == 0: return (False, '%s[%d]' % (fi.name, inner // elem_size(fi.ctype)))
    return None

def self_names(f):
    if f.kind in SELF_KINDS and f.params and f.self_index is not None: return set([f.params[f.self_index][1]])
    return set()

# ---- calls
CALL_NAMES = None
RT_CALLS = {'thunk_swv_memcpy': 'memcpy', 'swv_memcpy': 'memcpy', 'swv_memcpy_word_aligned': 'memcpy', 'thunk_swv_memset': 'memset', 'swv_memset': 'memset',
            'swv_memcmp': 'memcmp', 'rt_memclr_w': 'memclr', 'helper_free': 'operator delete', 'helper_free_thunk_1': 'operator delete',
            'helper_free_thunk_2': 'operator delete', 'helper_free_thunk_3': 'operator delete', 'helper_malloc': 'operator new',
            'helper_malloc_thunk_1': 'operator new', 'helper_malloc_thunk_2': 'operator new', 'swv_New': 'operator new', 'swv_New_2': 'operator new',
            'swv_NewArray': 'operator new', 'swv_GetGlobal00_thunk': 'swv_GetGlobal00', 'swv_SetGlobal00_thunk': 'swv_SetGlobal00'}
def class_of_ctor_name(n):
    g = FUNCS.get(n)
    return g.cls if g is not None and g.kind == 'ctor' else None
def class_of_dtor_name(n):
    g = FUNCS.get(strip_thunk(n))
    return g.cls if g is not None and g.kind in ('dtor', 'vdtor') else None
def rewrite_calls(code, f, lt):
    global CALL_NAMES
    if CALL_NAMES is None:
        names = set(n for n in FUNCS if FUNCS[n].kind != 'drop') | set(FLOAT_BUILD) | set(RT_CALLS) | set(n for n in FUNCS if n.startswith('thunk_'))
        names |= set(['swv_vec_new', 'swv_vec_delete', 'swv_vec_ctor', 'swv_vec_dtor', 'swv_CheckNotNull'])
        CALL_NAMES = re.compile(r'(?<![\w>.:])(' + '|'.join(sorted(names, key=len, reverse=True)) + r')\s*\(')
    selfs = self_names(f)
    pos = 0
    while True:
        m = CALL_NAMES.search(code, pos)
        if not m: return code
        n = m.group(1)
        try: close = match_paren(code, m.end() - 1)
        except ValueError: pos = m.end(); continue
        args = [rewrite_calls(a, f, lt) for a in split_args(code[m.end():close])]
        args = [a.strip() for a in args]
        rep = None
        if n in FLOAT_BUILD:
            kind = FLOAT_KIND[n]
            la = [lit_arg(a, kind) if kind else a for a in args]
            if n in ('swv_fflt', 'swv_ffltu', 'swv_ffix', 'swv_f2d', 'swv_d2f', 'double_to_float_checked', 'swv_dflt', 'swv_dfix'): la = [paren_if_needed(a) for a in la]
            if n == 'swv_fflt' and la:   # a signed word
                at_ = expr_type(strip_casts(args[0]), f, lt)
                if at_ and at_.startswith('uint'): la = ['(int32)' + la[0]]
            if n == 'swv_ffltu' and la: la = ['(uint32)' + la[0]]
            rep = FLOAT_BUILD[n].format(*la)
        elif n.startswith('thunk_') and n not in RT_CALLS:
            rep = rewrite_calls('%s(%s)' % (n[6:], ', '.join(args)), f, lt)
        elif n in RT_CALLS:
            r = RT_CALLS[n]
            if r == 'operator new': rep = 'operator new(%s)' % args[0]
            elif r == 'operator delete': rep = 'operator delete(%s)' % (('(void *)' + paren_if_needed(args[0])) if expr_type(args[0], f, lt) in INT_TYPES else args[0])
            elif r == 'memclr': rep = 'memset(%s, 0, %s)' % (re.sub(r'^\(uint32\)', '', args[0]), args[1])
            else:
                if r in ('memset', 'memcpy'): args = [re.sub(r'^\(uint32\)', '', a) if i < (1 if r == 'memset' else 2) else a for i, a in enumerate(args)]
                rep = '%s(%s)' % (r, ', '.join(args))
        elif n == 'swv_CheckNotNull': rep = 'swv::checkNotNull(%s)' % args[0]
        elif n == 'swv_vec_new':
            # swv_vec_new((uint8 *)swv_NewArray(count * size + cookie), count, size, cookie, ctor) -> new T[count]
            cls = class_of_ctor_name(strip_casts(args[4]).strip()) if len(args) > 4 else None
            cm = re.match(r'^operator new\((.*)\)$', strip_casts(args[0]).strip())
            if cls and cm: rep = 'new %s[%s]' % (cls, args[1])
            else: warn('vec_new form', f.name, args); rep = 'swv_vec_new(%s)' % ', '.join(args)
        elif n == 'swv_vec_delete':
            dn = strip_casts(args[2]).strip() if len(args) > 2 else ''
            dn = re.sub(r'^&?(\w+)::~\1$', lambda mm: '~' + mm.group(1), dn)
            if dn.startswith('~'): cls = dn[1:]
            else:
                lm = re.search(r'\b%s = \(uint32\)(\w+);' % re.escape(dn), CODE[f.name]) if re.match(r'^\w+$', dn) else None
                cls = class_of_dtor_name(lm.group(1) if lm else dn)
            if cls: rep = 'delete[] %s' % paren_if_needed(args[0] if expr_class(args[0], f, lt) == cls else '(%s *)%s' % (cls, paren_if_needed(args[0])))
            elif args[2] == '0' and args[3] == '1': rep = 'operator delete(%s)' % args[0]
            else: warn('vec_delete form', f.name, args); rep = 'swv_vec_delete(%s)' % ', '.join(args)
        elif n in ('swv_vec_ctor', 'swv_vec_dtor'): rep = 'SWV_VEC_DROP'   # the elements' construction / destruction: the C++ does it
        else:
            g = FUNCS[n]
            # float-typed parameters take float literals; object parameters take the object's class
            for i, (pt, pn) in enumerate(g.params):
                if i >= len(args): break
                if (n, pn) in HAND_PARAM_TYPE and HAND_PARAM_TYPE[(n, pn)].endswith('*'): args[i] = re.sub(r'^\(int32\)', '', args[i]).strip()
                k = ENT.get(('var', n, pn))
                if k in ('f', 'd'):
                    args[i] = lit_arg(args[i], k)
                    if pt.endswith('*'): args[i] = re.sub(r'^\((?:const )?uint32 \*\)\s*', '', args[i])
                pc = CLASSOF.get((n, pn)); is_obj = g.kind in SELF_KINDS and i == g.self_index
                if pc and pt.endswith('*') and not is_obj:
                    args[i] = cast_to_class(args[i], pc, f, lt, pt.startswith('const '))
                elif pt.endswith('*') and not pc and not is_obj:
                    ac = expr_class(args[i], f, lt)
                    if ac and strip_casts(args[i]) == args[i]: args[i] = '(%s)%s' % (cpp_type(pt), paren_if_needed(args[i]))
            cast_call_args(g, args, f, lt)
            if g.drop_idx:
                args = [a for i, a in enumerate(args) if i not in g.drop_idx]
                si_ = g.self_index
                if si_ is not None: si_ -= sum(1 for i in g.drop_idx if i < si_)
            else: si_ = g.self_index
            if g.kind in ('method', 'virtual', 'dtor', 'vdtor') and g.self_index is not None:
                si = si_; obj = args[si]; rest = args[:si] + args[si + 1:]
                so = strip_casts(obj).strip()
                if g.kind in ('dtor', 'vdtor'):
                    flag = rest[0] if rest else '0'
                    o = object_expr(obj, g.cls, f, lt)
                    if flag == '1': rep = 'delete %s' % paren_if_needed(o)
                    elif flag == '0': rep = '%s->~%s()' % (paren_if_needed(o), g.cls) if not o.startswith('&') else '%s.~%s()' % (o[1:], g.cls)
                    else: rep = '(%s ? (delete %s, 0) : (%s->~%s(), 0))' % (flag, paren_if_needed(o), paren_if_needed(o), g.cls); warn('destroy with a variable flag', f.name, n, flag)
                elif (so in selfs or so == 'this') and g.cls != f.cls and f.cls and g.cls in CLASSES and is_sub(g.cls, f.cls):
                    rep = 'static_cast<%s *>(this)->%s(%s)' % (g.cls, g.method, ', '.join(rest))   # the derived class's method: the guard proved the type
                elif so in selfs or so == 'this':
                    rep = '%s(%s)' % (g.method, ', '.join(rest))
                    if g.method in lt: rep = 'this->' + rep
                    if g.cls != f.cls and f.cls and g.cls in ancestors(f.cls):
                        between = [f.cls] + ancestors(f.cls)[:ancestors(f.cls).index(g.cls)]
                        if any(h.method == g.method and h.cls in between for h in FUNCS.values()) or g.kind == 'virtual': rep = '%s::%s' % (g.cls, rep)
                    if emitted_const(f) and g.kind in ('method', 'virtual') and not emitted_const(g): rep = 'const_cast<%s *>(this)->%s' % (f.cls, rep)
                else:
                    o = object_expr(obj, g.cls, f, lt)
                    if o.startswith('&'): rep = '%s.%s(%s)' % (o[1:] if re.match(r'^[\w\->.\[\]]+$', o[1:]) else '(%s)' % o[1:], g.method, ', '.join(rest))
                    else: rep = '%s->%s(%s)' % (paren_if_needed(o), g.method, ', '.join(rest))
            elif g.kind == 'static': rep = '%s::%s(%s)' % (g.cls, g.method, ', '.join(args))
            elif g.kind == 'ctor':
                first = strip_casts(args[0]).strip(); rest = args[1:]
                o = object_expr(args[0], g.cls, f, lt)
                if o.startswith('&'): rep = 'new (%s) %s(%s)' % (o, g.cls, ', '.join(rest))   # a member constructed in place
                else: rep = 'new (%s) %s(%s)' % (o, g.cls, ', '.join(rest))
                CTOR_CALLS.append((f.name, n, args[0]))
            elif g.kind == 'math': rep = 'Math::%s(%s)' % (MATH_NAMES[n], ', '.join(args))
            else: rep = '%s(%s)' % (cpp_name(g), ', '.join(args))
        code = code[:m.start()] + rep + code[close + 1:]; pos = m.start() + len(rep)
CTOR_CALLS = []
INT_TYPES = ('int32', 'uint32', 'int', 'int16', 'uint16', 'uint8', 'int8')
def cast_call_args(g, args, f, lt):
    """a pointer argument of another type than g's parameter: the cast the C hid in uint8 * (args align with g.params)"""
    for i, (pt, pn) in enumerate(g.params):
        if i >= len(args) or (g.kind in SELF_KINDS and i == g.self_index) or i in g.drop_idx: continue
        if re.search(r'[-+*/<>] ', args[i]): args[i] = fix_float_expr(args[i], f, lt)
        tt_ = decl_param_type(g, i); a_ = args[i].strip()
        if tt_ in ('float', 'double') or tt_ in NUM_INT:
            ak = num_kind(a_, f, lt)
            if tt_ in ('float', 'double'):
                if ak == 'l' and re.match(r'^-?\d+$', a_): args[i] = a_ + ('.0f' if tt_ == 'float' else '.0')
                elif ak == 'l' and re.match(r'^0x[0-9a-fA-F]{7,8}$', a_) and tt_ == 'float': args[i] = float_lit(int(a_, 16))
                elif ak == 'i' and tt_ == 'float': args[i] = as_float(a_, f, lt)
                continue
            if ak == 'f': args[i] = 'Math::floatBits(%s)' % a_; continue
            if ak != 'p': continue
        if not tt_ or '(' in tt_ or '[' in tt_ or a_ in ('NULL', '0') or a_.startswith(('new ', 'static_cast')): continue
        a_ = re.sub(r'^\*\(((?:const )?(?:uint32|int32)) \*(?: ?const)? \*\)\(&([\w\->.]+)\) \+ (\w+)$', r'(\1 *)\2 + \3', a_)
        sm_ = re.match(r'^\((const )?(?:uint32|int32) \*\)([\w\->.]+) \+ (\w+)$', a_)
        if sm_ and tt_.endswith('*') and tt_.count('*') == 1 and tt_.replace('const ', '').rstrip('* ').strip() in ('float', 'uint32', 'int32'):
            args[i] = '(%s)%s + %s' % (tt_, sm_.group(2), sm_.group(3)); continue
        cm = CAST.match(a_)
        if cm:
            ct = re.sub(r'\bconst\b|\s', '', cm.group(0).strip('() '))
            if tt_.endswith('*') and ct in ('uint8*', 'void*', 'int32*', 'uint32*', 'uint16*') and ct != re.sub(r'\bconst\b|\s', '', tt_) and re.sub(r'\bconst\b|\s', '', tt_).rstrip('*') not in CLASSES:
                args[i] = '(%s)%s' % (tt_, paren_if_needed(strip_casts(a_).strip()))
            elif tt_.endswith('*') and ct.rstrip('*') in CLASSES and re.sub(r'\bconst\b|\s', '', tt_).rstrip('*') not in CLASSES and re.sub(r'\bconst\b|\s', '', tt_) not in ('uint8*', 'void*'):
                args[i] = '(%s)%s' % (tt_, paren_if_needed(strip_casts(a_).strip()))
            elif tt_.endswith('**') and ct in GENERIC_PTRS and ct.endswith('**'):
                inner = strip_casts(a_).strip(); it_ = expr_type(inner, f, lt)
                args[i] = inner if it_ is not None and _norm(it_) == _norm(tt_) else '(%s)%s' % (tt_, paren_if_needed(inner))
            continue
        at_ = expr_type(a_, f, lt)
        if at_ is None: continue
        n1 = re.sub(r'\bconst\b|\s', '', tt_); n2 = re.sub(r'\bconst\b|\s', '', at_)
        if n1 == n2: continue
        c1 = n1.rstrip('*'); c2 = n2.rstrip('*')
        if tt_.endswith('*') and (at_.endswith('*') or at_ in INT_TYPES):
            if c1 in CLASSES and c2 in CLASSES and n1.count('*') == n2.count('*') == 1 and is_sub(c2, c1): continue
            if n2 == c1 and c1 in CLASSES and n1.count('*') == 1: args[i] = '&' + a_; continue   # the object itself
            args[i] = '(%s)%s' % (tt_, paren_if_needed(a_))
        elif tt_ in INT_TYPES and at_.endswith('*'): args[i] = '(%s)%s' % (tt_, paren_if_needed(a_))
def own_param_type(f, i):
    """the C++ type of f's i-th parameter as the body sees it (an override's own type: its alias local's)"""
    if i >= len(f.params): return None
    t, n = f.params[i]
    return HAND_PARAM_TYPE.get((f.name, n), cpp_type(t, ENT.get(('var', f.name, n)), CLASSOF.get((f.name, n))))
def decl_param_type(g, i):
    """the C++ type of g's i-th parameter as its signature declares it (an override: the declaring slot's)"""
    params, src = sig_params(g)
    if i >= len(params): return None
    t, n = params[i]; sn = src.params[i][1] if i < len(src.params) else n
    return HAND_PARAM_TYPE.get((src.name, sn), cpp_type(t, ENT.get(('var', src.name, sn)), CLASSOF.get((src.name, sn))))
def object_expr(obj, cls, f, lt):
    """the object argument of a method of cls: `x + 4` -> x (its RootInterface part), `&x->member`, a cast when needed"""
    o = strip_casts(obj).strip()
    try: o = strip_parens(o)
    except ValueError: pass
    m = re.match(r'^(\w+) \+ 4$', o)
    if m and has_iface(cls): o = m.group(1)
    if o.startswith('&') and re.match(r'^\w+(?:\[[^\]]+\])?$', o[1:]) and f.cls and field_by_name(f.cls, re.sub(r'\[.*', '', o[1:])) is not None and re.sub(r'\[.*', '', o[1:]) in lt:
        o = '&this->' + o[1:]   # a member object named like a parameter
    oc = expr_class(o, f, lt)
    if oc is None and o.startswith('&'): oc = expr_value_class(o[1:], f, lt)
    if oc is not None and (oc == cls or is_sub(oc, cls)): return o
    if o == 'this' or o in self_names(f): return o
    t0 = expr_type(o, f, lt)
    if t0 is not None and t0.replace('const ', '') == cls: return '&' + o
    if oc is not None and is_sub(cls, oc): return 'static_cast<%s *>(%s)' % (cls, paren_if_needed(o))
    if o.startswith('&') and re.match(r'^\w+(?:\[[^\]]+\])?$', o[1:]) and f.cls and field_by_name(f.cls, re.sub(r'\[.*', '', o[1:])) is not None and re.sub(r'\[.*', '', o[1:]) in lt:
        return '&this->' + o[1:]   # a member object named like a parameter
    return '(%s *)%s' % (cls, paren_if_needed(o))
def cast_to_class(a, cls, f, lt, const=False):
    if re.match(r'^\((?:const )?float \*\)[\w\->.]+ [-+] \w+$', a.strip()):   # a struct pointer stepped on its floats (fix_word_steps): kept whole
        return '(%s%s *)(%s)' % ('const ' if const else '', cls, a.strip())
    o = strip_casts(a).strip()
    try: o = strip_parens(o)
    except ValueError: pass
    m = re.match(r'^(\w+) \+ 4$', o)
    if m and has_iface(cls):   # the RootInterface part of an object: the conversion when its class is known, else the byte step
        xc = class_of(f, m.group(1))
        if xc is not None and has_iface(xc): return 'static_cast<%s%s *>(%s)' % ('const ' if const else '', cls, m.group(1))
        return '(%s%s *)(%s + 4)' % ('const ' if const else '', cls, m.group(1))
    m = re.match(r'^(.+) \+ 4$', o)
    if m and has_iface(cls) and m.group(1).count('(') == m.group(1).count(')'):   # the same on any object expression
        inner = m.group(1).strip(); ic = expr_class(inner, f, lt)
        if ic is None:
            it_ = expr_type(inner, f, lt)
            if it_ and it_.count('*') == 1 and _norm(it_).rstrip('*') in CLASSES: ic = _norm(it_).rstrip('*')
        if ic is not None and has_iface(ic): return 'static_cast<%s%s *>(%s)' % ('const ' if const else '', cls, paren_if_needed(inner))
        if ic is None: return '(%s%s *)(%s + 4)' % ('const ' if const else '', cls, inner)
    oc = expr_class(o, f, lt)
    if oc is None and o.startswith('&'): oc = expr_value_class(o[1:], f, lt)
    if oc is not None and (oc == cls or is_sub(oc, cls)): return o
    if o in ('NULL', '0'): return o
    t0 = expr_type(o, f, lt)
    if t0 is not None and t0.replace('const ', '') == cls: return '&' + o
    if oc is not None and is_sub(cls, oc): return 'static_cast<%s%s *>(%s)' % ('const ' if const else '', cls, paren_if_needed(o))
    t = expr_type(o, f, lt)
    if t is not None and t.replace('const ', '') == cls + ' *': return o
    if t is not None and o.startswith('&') and t.replace('const ', '').rstrip('* ').strip() in CLASSES:
        tc = t.replace('const ', '').rstrip('* ').strip(); path = []
        while tc != cls:   # the first field, as long as it is a member object
            fi = LAYOUT.get(tc, {}).get(0)
            if fi is None or not fi.member or fi.count != 1: path = None; break
            path.append(fi.name); tc = fi.member
        if path: return '%s.%s' % (o, '.'.join(path))
    return '(%s%s *)%s' % ('const ' if const else '', cls, paren_if_needed(o))

FREE_BY_CPP = {}
def call_type(e, f, lt):
    """the declared return type of a call expression `obj->m(...)`, `m(...)`, `Cls::m(...)`, `swv::fn(...)`"""
    try: op = e.rindex('(', 0, len(e) - 1)
    except ValueError: return None
    # the call's open parenthesis: the one matching the last character
    depth = 0; op = None
    for i in range(len(e) - 1, -1, -1):
        if e[i] == ')': depth += 1
        elif e[i] == '(':
            depth -= 1
            if depth == 0: op = i; break
    if op is None: return None
    head = e[:op].strip()
    mm = re.match(r'^(.+?)->(\w+)$', head, re.S)
    g = None
    if mm:
        bt = expr_type(mm.group(1), f, lt)
        if bt is None: return None
        c = bt.replace('const ', '').rstrip('* ').strip()
        if c not in CLASSES: return None
        g = method_func(c, mm.group(2))
    elif re.match(r'^\w+$', head) and f.cls: g = method_func(f.cls, head)
    elif re.match(r'^(\w+)::(\w+)$', head):
        c, n = head.split('::')
        if c == 'swv':
            if not FREE_BY_CPP:
                for h in FUNCS.values():
                    if h.kind == 'free': FREE_BY_CPP[cpp_name(h)] = h
            g = FREE_BY_CPP.get(head)
        elif c in CLASSES: g = next((h for h in CLASSES[c].methods if h.method == n and h.kind == 'static'), None)
    if g is None: return None
    try: return method_ret(g) if g.kind in ('method', 'virtual') else ret_type(g)
    except Exception: return None
def expr_type(e, f, lt):
    """the C++ type of an lvalue expression, or None"""
    e = e.strip()
    try: e = strip_parens(e)
    except ValueError: return None
    sm = re.match(r'^static_cast<([^<>]+)>\(', e)
    if sm: return sm.group(1).strip()
    if re.match(r'^&[\w\->.\[\]]+$', e):
        t = expr_type(e[1:], f, lt)
        return t + (' *' if not t.endswith('*') else '*') if t is not None else None
    if re.match(r'^\*[\w\->.\[\]]+$', e):
        t = expr_type(e[1:], f, lt)
        return t[:-1].strip() if t is not None and t.endswith('*') else None
    nm = re.match(r'^new (?:\([^()]*\) )?([A-Za-z_]\w*)', e)
    if nm: return nm.group(1) + ' *'
    if e.endswith(')'):
        ct = call_type(e, f, lt)
        if ct is not None: return ct
    cm = CAST.match(e)
    if cm: return re.sub(r'\s+', ' ', cm.group(0).strip('()')).strip()
    e = re.sub(r'\s+', '', e)
    im = re.match(r'^\(\(\(((?:const)?[A-Za-z_]\w*)(\*+)\)[\w\->.]+\)\)\[[^\[\]]+\]$', e)
    if im:   # ((T **)a.items)[i]: a T *
        stars = im.group(2)[:-1]
        return re.sub(r'^const(?=\w)', 'const ', im.group(1)) + (' ' + stars if stars else '')
    if e.startswith('&'):
        t = expr_type(e[1:], f, lt)
        return None if t is None else t + ('' if t.endswith('*') else ' ') + '*'
    cm = CAST.match(e)
    if cm: return re.sub(r'\s+', ' ', cm.group(0).strip('()')).strip()
    am = re.match(r'^\(?((?:[A-Za-z_]\w*(?:->|\.))*[A-Za-z_]\w*(?:\[[^\]]+\])?)([-+])(?![>=])(.+?)\)?$', e)
    if am and am.group(3).count('(') == am.group(3).count(')') and not re.search(r'[?:,]', am.group(3)):   # pointer arithmetic: the pointer's type
        t = expr_type(am.group(1), f, lt)
        if t is not None and t.endswith('*'):
            rt_ = expr_type(am.group(3), f, lt) if am.group(2) == '-' else None
            if rt_ is not None and rt_.endswith('*'): return 'int32'   # a difference of pointers is a count
            if t.replace('const ', '').strip() in ('Matrix4 *', 'Vec3 *') and t.count('*') == 1 and not re.search(r'\* (?:0x44|68|0xc|12)\b', am.group(3)):
                return ('const ' if t.startswith('const ') else '') + 'float *'   # stepped in words: a pointer into its floats
            if t.count('*') == 1 and t.replace('const ', '').rstrip('* ').strip() in CLASSES: return None   # an object plus an offset: a field's address, not an object
            return t
        return None
    am = re.match(r'^(\(\((?:const)?\w+\*+\)[\w\->.\[\]]+\))[-+](.+)$', e)
    if am and am.group(2).count('(') == am.group(2).count(')'):   # arithmetic on a cast base
        t = expr_type(am.group(1), f, lt)
        return t if t is not None and t.endswith('*') else None
    dm = re.match(r'^\*\((\w+) ?\*\*\)\(.*\)$', e)
    if dm: return dm.group(1) + ' *'   # *(T **)(address): a T *
    if ')->' in e or ').' in e:   # a chain after a call or a parenthesised expression
        depth = 0; split = None
        for i, ch in enumerate(e):
            if ch == '(': depth += 1
            elif ch == ')':
                depth -= 1
                if depth == 0 and i + 1 < len(e) and (e.startswith('->', i + 1) or e[i + 1] == '.'): split = i + 1; break
        if split:
            bt = expr_type(e[:split], f, lt)
            return walk_chain(bt, e[split:]) if bt is not None else None
    m = re.match(r'^([A-Za-z_]\w*)((?:->\w+|\.\w+|\[[^\]]*\])*)$', e)
    if not m: return None
    base = m.group(1); chain = m.group(2)
    if (base == 'this' or base in self_names(f)) and f.cls: t = f.cls + ' *'
    elif base in getattr(f, 'retype', {}): t = f.retype[base]
    elif base in lt and lt[base].endswith('[]'): t = lt[base][:-2] + ' *'
    elif base in lt and not lt[base].endswith('*') and re.search(r'^\s+(?:const )?%s %s\[' % (re.escape(lt[base]), re.escape(base)), f.body, re.M): t = var_type(f, base) + ' *'
    elif base in lt and lt[base].endswith('*') and re.search(r'^\s+(?:const )?%s\s*\**\s*%s\[' % (re.escape(lt[base].rstrip('* ')), re.escape(base)), f.body, re.M): t = var_type(f, base) + '*'
    elif base in lt and lt[base] in HAND_LAYOUT: t = lt[base]
    elif base in [n_ for t_, n_ in f.params] and f.kind not in ('drop', 'math', 'glue') and own_param_type(f, [n_ for t_, n_ in f.params].index(base)):
        t = own_param_type(f, [n_ for t_, n_ in f.params].index(base))
    elif base in lt: t = var_type(f, base)
    elif f.cls and field_by_name(f.cls, base) is not None and base not in lt:
        fi = field_by_name(f.cls, base); t = field_type(fi) + (' *' if fi.count > 1 else '')
    else: return None
    return walk_chain(t, chain)
def walk_chain(t, chain):
    """the type after the -> . [] steps of chain from a value of type t"""
    for p in re.findall(r'->\w+|\.\w+|\[[^\]]*\]', chain):
        t = t.replace('const ', '').strip()
        if p[0] == '[':
            if t.endswith('*'): t = t[:-1].strip()
            elif t.endswith(']'): t = re.sub(r'\[[^\]]*\]$', '', t).strip()
            else: return None
            continue
        cn = t.rstrip('* ').strip()
        cn = STRUCT_CLASS.get(cn, cn)
        if cn in CLASSES:
            fi = field_by_name(cn, p.lstrip('->.'))
            if fi is None: return None
            t = field_type(fi) + (' *' if fi.count > 1 else '')
        elif cn in STRUCTS:
            fl = next((x for x in STRUCTS[cn]['fields'] if x.name == p.lstrip('->.')), None)
            if fl is None: return None
            t = cpp_type(fl.type) + (' *' if fl.dims else '')
        else: return None
    return t

# ---- float / integer mixes: the listing's floats are words, so a float meeting a word is the word's bit pattern
NUM_INT = set(['uint32', 'int32', 'int16', 'uint16', 'int8', 'uint8', 'int', 'uint', 'unsigned int', 'boolean', 'char', 'AECHAR', 'int64', 'uint64',
               'long long', 'unsigned long long', 'size_t'])
OP_LEVELS = [['||'], ['&&'], ['|'], ['^'], ['&'], ['==', '!='], ['<=', '>=', '<', '>'], ['<<', '>>'], ['+', '-'], ['*', '/', '%']]
def kind_of_type(t):
    if t is None: return None
    t = re.sub(r'\bconst\b', '', t).strip()
    if t.endswith('*') or t.endswith(']') or '(*)' in t: return 'p'
    if t in ('float', 'double'): return 'f'
    if t in NUM_INT: return 'i'
    return None
def top_split(e):
    """(left, operator, right) at the lowest-precedence top-level binary operator of e (the rightmost of its level), or None"""
    for level in OP_LEVELS:
        depth = 0; i = 0; found = None
        while i < len(e):
            if e.startswith('static_cast<', i):
                j = e.index('>', i); i = j + 1; continue
            ch = e[i]
            if ch in '([': depth += 1; i += 1; continue
            if ch in ')]': depth -= 1; i += 1; continue
            if depth == 0 and ch == '?': return None   # a ternary: its branches are fixed apart
            if depth == 0:
                for op in level:
                    if not e.startswith(op, i): continue
                    nxt = e[i + len(op):i + len(op) + 1]; prev = e[:i].rstrip()
                    if op in ('<', '>') and (nxt in ('<', '>', '=') or (prev and prev[-1] in '<>-')): continue
                    if op in ('|', '&') and (nxt == op or (prev and prev[-1] == op)): continue
                    if op == '-' and nxt == '>': continue
                    if op in ('<<', '>>', '==', '!=', '<=', '>=') and nxt == '=': continue
                    if op in ('&', '*', '-', '+') and (not prev or prev[-1] in '(,=<>!&|^+-*/%?:['): continue   # unary
                    if op in ('+', '-') and re.search(r'(?<![\w.])\d+\.?\d*e$', prev): continue   # the exponent of a literal
                    if op in ('+', '-') and (nxt == op or (prev and prev[-1] == op)): continue   # ++ / --
                    found = (i, op)
                    i += len(op) - 1; break
            i += 1
        if found:
            i, op = found
            return e[:i].strip(), op, e[i + len(op):].strip()
    return None
def num_kind(e, f, lt):
    """the value kind of an expression: 'f' float, 'i' integer, 'p' pointer, 'l' an integer literal, None unknown"""
    e = e.strip()
    try: e = strip_parens(e)
    except ValueError: return None
    if not e: return None
    if re.match(r'^-?(?:\d+\.\d*(?:e[-+]?\d+)?f?|\d+e[-+]?\d+f?|\d+f)$', e): return 'f'
    if re.match(r'^-?(?:0x[0-9a-fA-F]+|\d+)[uUlL]*$', e) or e in ('NULL', 'true', 'false'): return 'l'
    tq = ternary_split(e)
    if tq:
        ks = set([num_kind(tq[1], f, lt), num_kind(tq[2], f, lt)]); ks.discard(None); ks.discard('l')
        return 'f' if 'f' in ks else ('p' if 'p' in ks else ('i' if 'i' in ks else None))
    im = re.match(r'^\((.+)\)\[[^\[\]]+\]$', e)
    if im and match_paren(e, 0) == len(e) - len(e[e.rindex('['):]) - 1:   # (pointer)[i]
        inner = im.group(1).strip()
        if inner.startswith('&'): return num_kind(inner[1:], f, lt)
        t = expr_type(inner, f, lt)
        return kind_of_type(t[:-1].strip()) if t is not None and t.endswith('*') else None
    sp = top_split(e)
    if sp:
        l, op, r = sp
        if op in ('||', '&&', '==', '!=', '<', '>', '<=', '>=', '|', '^', '&', '<<', '>>', '%'): return 'i'
        lk, rk = num_kind(l, f, lt), num_kind(r, f, lt)
        if 'p' in (lk, rk): return 'i' if lk == rk else 'p'
        if 'f' in (lk, rk): return 'f'
        if 'i' in (lk, rk): return 'i'
        if lk == rk == 'l': return 'l'
        return None
    if e[0] in '!~': return 'i'
    if e[0] in '-+': return num_kind(e[1:], f, lt)
    if e[0] == '*':
        cm = CAST.match(e[1:])
        if cm:
            t = re.sub(r'\s+', ' ', cm.group(0).strip('()')).strip()
            return kind_of_type(t[:-1].strip()) if t.endswith('*') else None
    sc = re.match(r'^static_cast<([\w :*]+)>\(', e)
    if sc and match_paren(e, sc.end() - 1) == len(e) - 1: return kind_of_type(sc.group(1).strip())
    m = re.match(r'^(\w+(?:::\w+)*)\(', e)
    if m and match_paren(e, m.end() - 1) == len(e) - 1:
        n = m.group(1)
        if n in ('Math::floatBits', 'Math::highWord', 'Math::lowWord'): return 'i'
        if n in ('Math::floatFromBits', 'Math::fabsf', 'Math::fromWords', 'Math::ieeeSqrt', 'Math::fmod'): return 'f'
    cm = CAST.match(e)
    if cm: return kind_of_type(re.sub(r'\s+', ' ', cm.group(0).strip('()')).strip())
    return kind_of_type(expr_type(e, f, lt))
def ternary_split(e):
    """(condition, then, else) of a top-level ternary, or None"""
    depth = 0; q = None
    for i, ch in enumerate(e):
        if ch in '([': depth += 1
        elif ch in ')]': depth -= 1
        elif ch == '?' and depth == 0: q = i; break
    if q is None: return None
    depth = 0
    for i in range(q + 1, len(e)):
        ch = e[i]
        if ch in '([': depth += 1
        elif ch in ')]': depth -= 1
        elif ch == ':' and depth == 0 and e[i - 1] != ':' and (i + 1 >= len(e) or e[i + 1] != ':'):
            return e[:q].strip(), e[q + 1:i].strip(), e[i + 1:].strip()
    return None
def word_deref(e):
    """`*(uint32 *)X` / `*(int32 *)X` (a word read through a cast pointer): X with its cast, or None"""
    m = re.match(r'^\*\((const )?(?:uint32|int32) \*\)(.+)$', e.strip())
    return m if m and (m.group(2)[0] in '(&' or re.match(r'^[\w\->.\[\]]+$', m.group(2))) else None
def items_index(e):
    """`((uint32 *)X)[i]` / `((const int32 *)X)[i]` (a word array element): (const, X, i), or None"""
    m = re.match(r'^\(\((const )?(?:uint32|int32) \*\)(.+)\)\[([^\[\]]+)\]$', e.strip())
    return m if m and match_paren(e.strip(), 0) == len(e.strip()) - len(m.group(3)) - 3 else None
def as_float(e, f, lt):
    """the float an integer-kinded expression stands for"""
    m = word_deref(e)
    if m: return '*(%sfloat *)%s' % (m.group(1) or '', m.group(2))
    m = items_index(e)
    if m: return '((%sfloat *)%s)[%s]' % (m.group(1) or '', m.group(2), m.group(3))
    s_ = e.strip()
    if s_[0] == '(' and match_paren(s_, 0) == len(s_) - 1: s_ = s_[1:-1].strip()
    sp = top_split(s_)
    if sp and sp[1] in ('+', '-', '*', '/'):   # a float already on one side: the word side is that float's bits
        l, op, r = sp
        lk, rk = num_kind(l, f, lt), num_kind(r, f, lt)
        if 'f' in (lk, rk):
            if lk == 'i': l = as_float(l, f, lt)
            elif lk == 'l' and re.match(r'^0x[0-9a-fA-F]{7,8}$', l): l = float_lit(int(l, 16))
            if rk == 'i': r = as_float(r, f, lt)
            elif rk == 'l' and re.match(r'^0x[0-9a-fA-F]{7,8}$', r): r = float_lit(int(r, 16))
            return '(%s %s %s)' % (l, op, r)
        if lk == 'i' and rk == 'i' and not re.search(r'[&|^~]|<<|>>', s_):   # two word reads under a float operator: both floats
            return '(%s %s %s)' % (as_float(l, f, lt), op, as_float(r, f, lt))
    return 'Math::floatFromBits(%s)' % s_   # word arithmetic: the result's bits are the float
def fix_float_expr(e, f, lt):
    """an arithmetic or relational operator on a float and a word: the word is the float's bits"""
    s = e.strip()
    if not s: return e
    lead, trail = e[:len(e) - len(e.lstrip())], e[len(e.rstrip()):]
    if s[0] == '(' and match_paren(s, 0) == len(s) - 1: return lead + '(' + fix_float_expr(s[1:-1], f, lt) + ')' + trail
    tq = ternary_split(s)
    if tq: return lead + fix_float_expr(tq[0], f, lt) + ' ? ' + fix_float_expr(tq[1], f, lt) + ' : ' + fix_float_expr(tq[2], f, lt) + trail
    sp = top_split(s)
    if sp:
        l, op, r = sp
        l, r = fix_float_expr(l, f, lt), fix_float_expr(r, f, lt)
        if op in ('+', '-', '*', '/', '<', '>', '<=', '>=', '==', '!='):
            lk, rk = num_kind(l, f, lt), num_kind(r, f, lt)
            if lk == 'f' and rk == 'i': r = as_float(r, f, lt)
            elif lk == 'i' and rk == 'f': l = as_float(l, f, lt)
            elif lk == 'f' and re.match(r'^0x[0-9a-fA-F]{7,8}$', r):   # a float against a word constant: the representation's
                if op in ('<', '>', '<=', '>=', '==', '!='): l = 'Math::floatBits(%s)' % l
                else: r = float_lit(int(r, 16))
            elif rk == 'f' and re.match(r'^0x[0-9a-fA-F]{7,8}$', l):
                if op in ('<', '>', '<=', '>=', '==', '!='): r = 'Math::floatBits(%s)' % r
                else: l = float_lit(int(l, 16))
        elif op in ('>>', '<<', '&', '|', '^', '%'):   # a bit operator on a float: on its bits
            if num_kind(l, f, lt) == 'f': l = 'Math::floatBits(%s)' % l
            if num_kind(r, f, lt) == 'f': r = 'Math::floatBits(%s)' % r
        return lead + l + ' ' + op + ' ' + r + trail
    if s[0] in '!~-+': return lead + s[0] + fix_float_expr(s[1:], f, lt) + trail
    sc = re.match(r'^static_cast<[\w :*]+>\(', s)
    if sc and match_paren(s, sc.end() - 1) == len(s) - 1: return lead + sc.group(0) + fix_float_expr(s[sc.end():-1], f, lt) + ')' + trail
    m = re.match(r'^([\w\->.\[\]]+(?:::\w+)*)\(', s)
    if m and match_paren(s, m.end() - 1) == len(s) - 1:
        args = split_args(s[m.end():-1])
        return lead + s[:m.end()] + ', '.join(fix_float_expr(a, f, lt).strip() for a in args) + ')' + trail
    cm = CAST.match(s)
    if cm and not s[cm.end():].lstrip().startswith(('->', '.', '[')):
        inner = fix_float_expr(s[cm.end():], f, lt)
        if re.match(r'^\((?:u?int32|uint|int)\)$', cm.group(0).replace(' ', '')) and num_kind(inner, f, lt) == 'f':
            inner = 'Math::floatBits(%s)' % inner.strip()   # an integer cast of a float in the listing: its bits
        return lead + cm.group(0) + inner + trail
    return e
def fix_float_mix(code, f, lt):
    """the statements where a float and a word meet: a word-typed local only ever given floats becomes a float; else the
       store or the operand gets the bit cast (Math::floatBits / Math::floatFromBits, or a float view of a word read)"""
    rt_ = getattr(f, 'retype', None)
    if rt_ is None: rt_ = f.retype = {}
    # word locals (scalars and arrays) assigned floats only, and never used as bits: floats
    for m in list(re.finditer(r'^([ \t]+)(?:const )?(u?int32|uint|int)( +)(\w+)((?:\[[^\]]*\])*)((?: = [^;]+)?);[ \t]*$', code, re.M)):
        v, dims, init = m.group(4), m.group(5), m.group(6)
        rhs = [init[3:]] if init else []
        rhs += [x for x in re.findall(r'(?<![\w>.])%s(?:\[[^\]]+\])? = ([^;{}]+);' % re.escape(v), code)]
        if not rhs: continue
        kinds = set(num_kind(x, f, lt) for x in rhs)
        if kinds != set(['f']) and kinds != set(['f', 'l']): continue
        if re.search(r'(?<![\w>.])%s\b(?:\[[^\]]+\])?\s*(?:>>|<<|&(?!&)|\|(?!\|)|\^|%%|[-+*/&|^]?= *\(u?int)|(?:>>|<<|&|\||\^|%%|~)\s*%s\b|\[%s\]|\(u?int32\)%s\b' % ((re.escape(v),) * 4), code): continue
        code = code[:m.start()] + m.group(1) + 'float' + m.group(3) + v + dims + init + ';' + code[m.end():]
        rt_[v] = 'float *' if dims else 'float'
    code = re.sub(r'\(Math::floatBits\(((?:[^()]|\([^()]*\))*)\) & 0x7fffffff\)', r'Math::fabsf(\1)', code)   # |x| of a cell
    code, parts = mask(code)
    out = []; lines = code.split('\n'); li = 0
    while li < len(lines):
        line = lines[li]; li += 1
        def core_of(x):   # the statement without its trailing (masked) comment
            c = re.sub(r'(?:\s*\x01\d+\x01)+\s*$', '', x.rstrip()); return c, x.rstrip()[len(c):]
        st, tail = core_of(line.strip())
        cm_ = re.match(r'^((?:else )?(?:if|while) \()(.*)$', st)
        if cm_:   # a condition, possibly continued on the next lines: its expression
            open_ = cm_.group(2); k = li
            while open_.count('(') + 1 > open_.count(')') and k < len(lines): open_ += '\n' + lines[k]; k += 1
            try: close_ = match_paren(cm_.group(1) + open_, len(cm_.group(1)) - 1)
            except ValueError: out.append(line); continue
            whole = cm_.group(1) + open_; cond = whole[len(cm_.group(1)):close_]
            fixed = fix_float_expr(' '.join(x.strip() for x in cond.split('\n')), f, lt) if '\n' in cond else fix_float_expr(cond, f, lt)
            if fixed.strip() == ' '.join(x.strip() for x in cond.split('\n')).strip(): out.append(line); continue   # unchanged: keep the layout
            indent_ = line[:len(line) - len(line.lstrip())]
            out.append(indent_ + cm_.group(1) + fixed + whole[close_:]); li = k; continue
        if st.startswith('return ') and st.endswith(';'):
            out.append(line[:len(line) - len(line.lstrip())] + 'return ' + fix_float_expr(st[7:-1], f, lt) + ';' + tail); continue
        if st and not st.endswith((';', '{', '}', ':', ',')) and not st.startswith(('for (', 'while (', 'if (', 'else', 'case ', 'switch', 'do', '}', '#')) and re.search(r'(?<![=!<>])=(?!=)', st):
            joined = [line]   # a statement continued on the next lines
            while li < len(lines) and not core_of(lines[li])[0].endswith((';', '{', '}')): joined.append(lines[li]); li += 1
            if li < len(lines) and core_of(lines[li])[0].endswith(';'): joined.append(lines[li]); li += 1
            else: out.extend(joined); continue
            line = joined[0].rstrip() + ' ' + ' '.join(x.strip() for x in joined[1:]); st, tail = core_of(line.strip())
        if not st.endswith(';') or st.startswith(('for (', 'while (', 'if (', 'return ', 'else', 'case ', 'default:', '}', 'delete ', 'goto ')) or st.startswith('switch'):
            out.append(line); continue
        body = st[:-1]
        # the one top-level assignment operator
        depth = 0; pos = None; op = None
        for i, ch in enumerate(body):
            if ch in '([': depth += 1
            elif ch in ')]': depth -= 1
            elif depth == 0 and ch == '=' and body[i + 1:i + 2] != '=' and body[i - 1:i] not in ('=', '!', '<', '>'):
                pos = i; op = '='
                if body[i - 1:i] in ('+', '-', '*', '/', '|', '&', '^', '%'): pos = i - 1; op = body[i - 1] + '='
                break
            elif depth == 0 and ch == '=' and body[i - 2:i] in ('<<', '>>'):
                pos = i - 2; op = body[i - 2:i] + '='; break
        indent = line[:len(line) - len(line.lstrip())]
        if pos is None:
            if re.match(r'^[\w\->.:]+\(.*\)$', body): out.append(indent + fix_float_expr(body, f, lt) + ';' + tail)   # a call statement
            else: out.append(line)
            continue
        lhs, rhs = body[:pos].strip(), body[pos + len(op):].strip()
        if not lhs or not rhs or '(' in lhs and not word_deref(lhs) and not items_index(lhs) and not re.match(r'^[\w\->.\[\]()]+$', lhs): out.append(line); continue
        dm = re.match(r'^((?:const |static )*)([A-Za-z_][\w:]*(?: \*+| ))\s*(\**[A-Za-z_]\w*(?:\[[^\]]*\])*)$', lhs)
        if dm:   # a declaration with an initialiser
            t = (dm.group(2).strip() + ('*' * dm.group(3).count('*'))).strip()
            if dm.group(3).endswith(']'): t += ' *'
            lk = kind_of_type(t); target = dm.group(3).lstrip('*')
        else:
            lk = num_kind(lhs, f, lt); target = lhs
            pp_ = re.match(r'^\*(\w+)(\+\+|--)$', lhs)   # *p++ through a word pointer: a word
            if lk is None and pp_ and (var_type(f, pp_.group(1)) or '').replace('const ', '').strip() in ('uint32 *', 'int32 *'): lk = 'i'
        new_rhs = fix_float_expr(rhs, f, lt)
        rk = num_kind(new_rhs, f, lt)
        if lk == 'f' and re.match(r'^0x[0-9a-fA-F]{7,8}$', new_rhs) and op == '=': new_rhs = float_lit(int(new_rhs, 16))   # a float's bits
        elif lk == 'f' and rk == 'i':
            if op == '=': new_rhs = as_float(new_rhs, f, lt)
            else: new_rhs = 'Math::floatFromBits(Math::floatBits(%s) %s %s)' % (target, op[:-1], new_rhs); op = '='
        elif lk == 'i' and rk == 'f':
            wd = word_deref(lhs) if not dm else None; ii = items_index(lhs) if not dm else None
            pp = re.match(r'^\*(\w+)(\+\+|--)$', lhs.strip()) if not dm else None   # *p++ = float through a word pointer
            if wd and op == '=': lhs = '*(float *)%s' % wd.group(2)
            elif ii and op == '=': lhs = '((float *)%s)[%s]' % (ii.group(2), ii.group(3))
            elif pp and op == '=' and (var_type(f, pp.group(1)) or '').replace('const ', '').strip() in ('uint32 *', 'int32 *'): lhs = '*(float *)%s%s' % (pp.group(1), pp.group(2))
            elif op == '=': new_rhs = 'Math::floatBits(%s)' % new_rhs
            else: new_rhs = 'Math::floatBits(Math::floatFromBits(%s) %s %s)' % (target, op[:-1], new_rhs); op = '='
        out.append('%s%s %s %s;%s' % (indent, lhs, op, new_rhs, tail))
    return unmask('\n'.join(out), parts)

# ---- the native object behind a BREW wrapper
def rewrite_pnative(code, f):
    """V = (uint8 *)po->pNative; if (V != NULL) V -= 4; -> V = static_cast<Cls *>((RootInterface *)po->pNative);
       X = (uint8 *)Y->pNative; (other wrapped objects) -> X = static_cast<Cls *>((RootInterface *)Y->pNative)"""
    def rep(m):
        v, po = m.group(1), m.group(2)
        cls = class_of(f, v) or 'Object3D'
        return '%s = static_cast<%s *>((RootInterface *)%s->pNative);' % (v, cls, po)
    code = re.sub(r'(\w+) = \((?:const )?uint8 \*\)(\w+)->pNative;\s*if \(\1 != NULL\)\s*\1 -= 4;', rep, code)
    def rep2(m):
        v, po = m.group(1), m.group(2)
        cls = class_of(f, v) or 'Object3D'
        return '%s = %s != NULL ? static_cast<%s *>((RootInterface *)%s->pNative) : NULL;' % (v, po, cls, po)
    code = re.sub(r'(\w+) = (\w+) != NULL \? \((?:const )?uint8 \*\)\2->pNative : NULL;\s*if \(\1 != NULL\)\s*\1 -= 4;', rep2, code)
    code = re.sub(r'(\w+) = (\w+) != NULL \? \((?:const )?uint8 \*\)\2->pNative - 4 : NULL;', rep2, code)
    def rep3(m):
        v, po = m.group(1), m.group(2)
        cls = class_of(f, v) or 'Object3D'
        return '%s = static_cast<%s *>((RootInterface *)%s->pNative);' % (v, cls, po)
    code = re.sub(r'(\w+) = \((?:const )?uint8 \*\)(\w+)->pNative;(?=\s*(?:\n|$))(?!\s*if \(\1 != NULL\))', rep3, code)
    def rep4(m):   # the struct-typed (const) form: v = (const SwvX *)po->pNative; if (v != NULL) v = (const SwvX *)((const uint8 *)v - 4);
        v, const, st, po = m.group(1), m.group(2) or '', m.group(3), m.group(4)
        cls = class_of(f, v) or STRUCT_CLASS.get(st) or 'Object3D'
        return '%s = static_cast<%s%s *>((%sRootInterface *)%s->pNative);' % (v, const, cls, const, po)
    code = re.sub(r'(\w+) = \((const )?(\w+) \*\)(\w+)->pNative;\s*if \(\1 != NULL\)\s*\1 = \((?:const )?[\w ]+\*\)\(\((?:const )?uint8 \*\)\1 - 4\);', rep4, code)
    # the reference count at pNative + 4: the Object3D's
    code = re.sub(r'\*\(int32 \*\)\(\((?:const )?uint8 \*\)(\w+)->pNative \+ 4\)', r'((RootInterface *)\1->pNative)->refCount', code)
    # storing: pNative = obj + 4 -> (RootInterface *)obj
    def store(m):
        v = m.group(2)
        return '%spNative = static_cast<RootInterface *>(%s);' % (m.group(1), v)
    code = re.sub(r'(\b[\w\->.]*)pNative = (?:\((?:void|uint8) \*\))?\(?(\w+) \+ 4\)?;', store, code)
    return code

# ---- constructors and destructors
def rewrite_ctor(f):
    code = f.body; c = CLASSES[f.cls]; p = f.params[0][1]
    # the self-allocating prologue of some constructors: `if (x == NULL) x = helper_malloc...(size); if (x != NULL) { ... }`
    m = re.search(r'\n  if \(%s == NULL\)\s*%s = \((?:uint8|uint32) \*\)helper_malloc\w*\((0x[0-9a-f]+|\d+)\);\n' % (p, p), code)
    if m: code = code[:m.start()] + '\n' + code[m.end():]; f.alloc_size = m.group(1)
    m = re.search(r'\n  if \(%s == NULL\) \{\s*%s = \([\w ]+\*\)helper_malloc\w*\((0x[0-9a-f]+|\d+)\);\s*if \(%s == NULL\)\s*return NULL;\s*\}\n' % (p, p, p), code)
    if m: code = code[:m.start()] + '\n' + code[m.end():]; f.alloc_size = m.group(1)
    m = re.search(r'\n  if \(%s == NULL\)\s*return \((?:uint8|uint32) \*\)helper_malloc\w*\((0x[0-9a-f]+|\d+)\);\n' % p, code)
    if m: code = code[:m.start()] + '\n' + code[m.end():]; f.alloc_size = m.group(1)
    code = re.sub(r'\n  return %s;\n\}$' % p, '\n}', code)
    # a loop constructing the bases of member arrays through a word pointer (the members' constructors do it)
    code = re.sub(r'\n  for \([^\n]*\) \{\n    (\w+) = \(uint32 \*\)\(%s \+ (0x[0-9a-f]+|\d+) \+ \w+ \* (?:0x[0-9a-f]+|\d+)\);\n(?:    \1\[\d+\] = [^;\n]+;\n)+  \}' % p,
                  lambda m: '\n' if int(m.group(2), 0) in MEMBERS.get(c.name, {}) else m.group(0), code)
    m = re.search(r'\n  if \(%s != NULL\) \{\n(.*)\n  \}\n  return %s;\n\}$' % (p, p), code, re.S)
    if m:
        inner = re.sub(r'^  ', '', m.group(1), flags=re.M)
        code = code[:m.start()] + '\n' + inner + '\n}'
    al = vtable_aliases(CODE[f.name])
    words = dict((k, v_) for k, v_ in aliases_of(f).items() if v_[0] == p)   # word aliases of the object (a synthesised ctor builds through one)
    pn = '(?:%s)' % '|'.join(re.escape(x) for x in [p] + list(words))
    # the base construction -> the initialiser; the member constructions and the vtable stores go
    init = ''
    if c.base and CLASSES[c.base].ctor:
        bf = CLASSES[c.base].ctor
        cm = re.compile(r'\n  %s\((?:\(uint8 \*\))?%s(?:,([^;]*))?\);[^\n]*\n' % (bf.name, pn)).search(code)
        if cm:
            code = code[:cm.start()] + '\n' + code[cm.end():]
            if cm.group(1): init = ' : %s(%s)' % (c.base, ', '.join(a.strip() for a in split_args(cm.group(1))))
        else: warn('ctor: no base construction found', f.name, bf.name)
    for sc_ in STATELESS:
        code = re.sub(r'\n  swv%s_Construct\w*\((?:\(uint8 \*\))?%s(?: \+ (?:0x[0-9a-f]+|\d+))?\);[^\n]*\n' % (sc_, pn), '\n', code)
    for mo, (mc, n) in member_offsets(c.name):
        offs = set(['0x%x' % mo, '%d' % mo] + ['0x%x' % (mo // sz) for _, sz, _ in words.values() if mo % sz == 0] + ['%d' % (mo // sz) for _, sz, _ in words.values() if mo % sz == 0])
        code = re.sub(r'\n  swv\w+_Construct\w*\((?:\(uint8 \*\))?\(?%s \+ (?:%s)\)?\);[^\n]*\n' % (pn, '|'.join(re.escape(o) for o in offs)), '\n', code)
    code = re.sub(r'\n  swv_vec_ctor\((?:\(uint8 \*\))?\(?%s \+ (?:0x[0-9a-f]+|\d+)\)?,(?:\(uint8 \*\))?\(?%s \+ (?:0x[0-9a-f]+|\d+)\)?,(?:0x[0-9a-f]+|\d+),\(uint32\)\w+\);[^\n]*\n' % (pn, pn), '\n', code)
    code = drop_table_stores(code, f, p, al)
    code = re.sub(r'\n  return %s;\n\}$' % p, '\n}', code)
    code = re.sub(r'\breturn %s;' % p, 'return;', code)
    f.ctor_init = init
    return code
def member_offsets(cname):
    """(offset, (member class, count)) for every element of the class's member objects (a member array gives one per element)"""
    out = []
    for mo, (mc, n) in MEMBERS.get(cname, {}).items():
        sz = CLASSES[mc].size or 4
        for k in range(n): out.append((mo + k * sz, (mc, n)))
    return out
def drop_table_stores(code, f, p, al):
    """the compiler's vtable stores (and the inline member array constructions they frame)"""
    words = dict((k, v) for k, v in aliases_of(f).items() if v[0] == p)
    wnames = '|'.join(re.escape(w) for w in words) or 'NEVER'
    tbl = r'(?:\(uint32\)VTABLE_[0-9A-F]+(?: \+ (?:0x[0-9a-f]+|\d+))?|(?:%s)(?: \+ (?:0x[0-9a-f]+|\d+))?)' % ('|'.join(re.escape(a) for a in al) or 'NEVER')
    code = re.sub(r'\n[^\n]*\*\((?:u?int32) \*\)\(?%s(?: \+ (?:0x[0-9a-f]+|\d+))?\)? = %s;[^\n]*' % (p, tbl), '', code)
    code = re.sub(r'\n[^\n]*\b(?:%s)\[(?:0x[0-9a-f]+|\d+)\] = %s;[^\n]*' % (wnames, tbl), '', code)
    structal = [p] + re.findall(r'\b(\w+) = \((?:const )?\w+ \*\)%s;' % re.escape(p), code)
    code = re.sub(r'\n[^\n]*\b(?:%s)->field_00\[\d+\] = %s;[^\n]*' % ('|'.join(re.escape(a) for a in structal), tbl), '', code)   # the struct-typed form
    code = re.sub(r'\n  (?:uint32 )?(?:%s) = \(uint32\)VTABLE_[0-9A-F]+(?: \+ (?:0x[0-9a-f]+|\d+))?;[^\n]*' % ('|'.join(re.escape(a) for a in al) or 'NEVER'), '', code)
    return code
def rewrite_dtor(f):
    code = f.body; c = CLASSES[f.cls]; p = f.params[0][1]
    flag = f.params[1][1] if len(f.params) > 1 else 'deleting'
    al = vtable_aliases(CODE[f.name])
    code = re.sub(r'\n  if \(%s != 0\)\s*helper_free\w*\(%s\);[^\n]*\n' % (flag, p), '\n', code)
    code = re.sub(r'\n  if \(%s != 0\)\s*helper_free\w*\(%s\);' % (flag, p), '\n', code)
    code = re.sub(r'\n  if \(%s != 0\) \{\s*helper_free\w*\(%s\);\s*\}' % (flag, p), '\n', code)
    if c.base:
        bd = [g for g in CLASSES[c.base].methods if g.kind in ('dtor', 'vdtor')]
        for g in bd:
            cm = re.compile(r'\n  %s\((?:\(uint8 \*\))?%s,0\);[^\n]*\n' % (g.name, p)).search(code)
            if cm:
                if code[cm.end():].strip() != '}': warn('dtor: base destruction is not the last statement', f.name)
                code = code[:cm.start()] + '\n' + code[cm.end():]
        if not bd: pass
    # the members' destructions: explicit calls, and the inline array teardowns (table store .. root table store)
    for mo, (mc, n) in member_offsets(c.name):
        code = re.sub(r'\n  swv\w+_Destroy\w*\((?:\(uint8 \*\))?%s \+ (?:0x%x|%d),0\);[^\n]*\n' % (p, mo, mo), '\n', code)
        code = re.sub(r'\n  swv_vec_dtor\(%s \+ (?:0x[0-9a-f]+|\d+),%s \+ (?:0x[0-9a-f]+|\d+),-?(?:0x[0-9a-f]+|\d+),\(uint32\)\w+\);[^\n]*\n' % (p, p), '\n', code)
        # inline: `*(uint32 *)(x + mo) = VTABLE_T; ... *(uint32 *)(x + mo) = VTABLE_0100203C;`
        roots = '|'.join([r'\(uint32\)VTABLE_0100203C'] + [re.escape(a) for a, t in al.items() if t == 'VTABLE_0100203C'])
        pat = re.compile(r'\n  \*\(uint32 \*\)\(%s \+ (?:0x%x|%d)\) = (?:\(uint32\)VTABLE_[0-9A-F]+|\w+(?: \+ (?:0x[0-9a-f]+|\d+))?);.*?\n  \*\(uint32 \*\)\(%s \+ (?:0x%x|%d)\) = (?:%s);[^\n]*' % (p, mo, mo, p, mo, mo, roots), re.S)
        code = pat.sub('\n', code)
        wd = dict((k, v) for k, v in aliases_of(f).items() if v[0] == p)
        for wname, (b_, sz, t_) in wd.items():
            if mo % sz: continue
            pat = re.compile(r'\n  %s\[(?:0x%x|%d)\] = (?:\(uint32\)VTABLE_[0-9A-F]+|\w+(?: \+ (?:0x[0-9a-f]+|\d+))?);.*?\n  %s\[(?:0x%x|%d)\] = (?:%s);[^\n]*' % (wname, mo // sz, mo // sz, wname, mo // sz, mo // sz, roots), re.S)
            code = pat.sub('\n', code)
    roots = '|'.join([r'\(uint32\)VTABLE_0100203C'] + [re.escape(a) for a, t in al.items() if t == 'VTABLE_0100203C'])
    for am in list(re.finditer(r'\n  (?:uint8 \*)?(\w+) = (?:\(uint8 \*\))?\(?%s \+ (0x[0-9a-f]+|\d+)\)?;[^\n]*' % p, code)):
        v, off = am.group(1), int(am.group(2), 0)
        if off not in MEMBERS.get(c.name, {}): continue
        pat = re.compile(r'\n  \*\(uint32 \*\)%s = (?:\(uint32\)VTABLE_[0-9A-F]+|\w+(?: \+ (?:0x[0-9a-f]+|\d+))?);.*?\n  \*\(uint32 \*\)%s = (?:%s);[^\n]*' % (v, v, roots), re.S)
        if pat.search(code): code = pat.sub('\n', code); code = code.replace(am.group(0), '\n')
    code = drop_table_stores(code, f, p, al)
    if re.search(r'\b%s\b' % flag, code_of(code)): warn('dtor still uses its flag', f.name, flag)
    return code

# ---- the `new` idioms
def _analyze_new(v, body):
    """the construction statements after an allocation: (class, ctor arguments, the other statements)"""
    lines = [l.strip() for l in body.strip().split('\n') if l.strip()]
    cls = None; rest = []; tables = []; cargs = ''
    for l in lines:
        cm = re.match(r'^(swv\w+_Construct\w*)\((?:\([\w \*]+\))?%s(?:,(.*))?\);$' % v, l)
        if cm and cm.group(2): cargs = ', '.join(a.strip() for a in split_args(cm.group(2)))
        tm = re.match(r'^\*\(uint32 \*\)%s = \(uint32\)(VTABLE_[0-9A-F]+);' % v, l) or re.match(r'^%s\[0\] = \(uint32\)(VTABLE_[0-9A-F]+);' % v, l)
        zm = re.match(r'^\*\((?:u?int32) \*\)\(%s \+ (?:4|8|0xc)\) = 0;' % v, l) or re.match(r'^%s\[[123]\] = 0;' % v, l)
        if cm and FUNCS.get(cm.group(1)) is not None and FUNCS[cm.group(1)].kind == 'ctor': cls = FUNCS[cm.group(1)].cls
        elif tm: tables.append(tm.group(1))
        elif zm and tables: pass
        else: rest.append(l)
    if tables:
        t = TABLES.get(tables[-1])
        if t is not None and t.primary: t = t.primary
        if t is not None and t.cls and t.cls != 'RootObject': cls = t.cls
    return cls, cargs, rest
def rewrite_new(code, f, lt):
    """x = (T *)swv_New*(size); if (x != NULL) { swvX_Construct(x, args); } -> x = new X(args); (the test goes: swv_New throws)
       x = (T *)helper_malloc*(size); if (x != NULL) { ... } -> x = new (swv::nothrow) X(args); if (x != NULL) { the rest }
       in the assignment and the declaration form; the other statements of the block stay"""
    alloc_re = re.compile(r'^(\s+)((?:[\w ]+\*)?)(\w+) = \([\w \*]+\)(swv_New\w*|helper_malloc\w*)\((0x[0-9a-f]+|\d+)\);[^\n]*$', re.M)
    pos = 0
    while True:
        am = alloc_re.search(code, pos)
        if not am: break
        pos = am.end()
        indent, decl, v, alloc, size = am.groups()
        bm = re.compile(r'\n(\s+)if \(%s != NULL\) \{\n(.*?)\n\1\}\n' % re.escape(v), re.S).search(code, am.end())
        if not bm: continue
        nxt = alloc_re.search(code, am.end())
        if nxt and nxt.start() < bm.start(): continue
        between = code[am.end():bm.start()]
        if decl == '' and between.strip(): continue   # statements between the allocation and its test: left alone
        if decl and re.search(r'^\s+[^\s].*[^;]\s*$', between, re.M) and not re.search(r'^\s*(?:\w[\w \*]*\w\s*\**\s*\w+(?:\[[^\]]*\])?(?: = [^;]+)?;\s*)*$', between): continue
        cls, cargs, rest = _analyze_new(v, bm.group(2))
        if cls is None: continue
        NEW_CLASSES[(f.name, v)] = cls
        nothrow = alloc.startswith('helper_malloc')
        newexpr = 'new %s%s%s' % ('(swv::nothrow) ' if nothrow else '', cls, ('(%s)' % cargs) if cargs else '')
        bind = bm.group(1)
        if rest and nothrow: block = '\n%sif (%s != NULL) {\n%s\n%s}\n' % (bind, v, '\n'.join(bind + '  ' + l for l in rest), bind)
        elif rest: block = '\n' + '\n'.join(bind + l for l in rest) + '\n'
        else: block = '\n'
        code = code[:bm.start()] + block + code[bm.end():]
        stmt = '%s%s%s = %s;' % (indent, decl, v, newexpr)
        code = code[:am.start()] + stmt + code[am.end():]
        pos = am.start() + len(stmt)
    code = re.sub(r'\n(\s+)(\w+) = \([\w \*]+\)swv_New\w*\((0x[0-9a-f]+|\d+)\);\n\s+(swv\w+_Construct\w*\((?:\([\w \*]+\))?\2(?:,[^;]*)?\);)\n',
                  lambda m: _rep_plain(m, _rep_from_analyze), code)
    return code
def _rep_from_analyze(m):
    v, body = m.group(1), m.group(3)
    cls, cargs, rest = _analyze_new(v, body)
    if cls is None: return m.group(0)
    out = '%s = new %s%s;' % (v, cls, ('(%s)' % cargs) if cargs else '')
    if rest: out += '\n  ' + '\n  '.join(rest)
    return '\n  ' + out + '\n'
def _rep_plain(m, rep):
    indent, v, size, stmt = m.group(1), m.group(2), m.group(3), m.group(4)
    class M:
        def __init__(self, g): self.g = g
        def group(self, i): return self.g[i]
    r = rep(M([m.group(0), v, size, stmt]))
    if r == m.group(0): return r
    return '\n' + indent + r.strip('\n').replace('\n  ', '\n' + indent) + '\n'
def _rep_nested(m, rep):
    indent, v, size, body = m.group(1), m.group(2), m.group(3), m.group(4)
    class M:
        def __init__(self, g): self.g = g
        def group(self, i): return self.g[i]
    r = rep(M([m.group(0), v, size, body]))
    if r == m.group(0): return r
    return '\n' + indent + r.strip('\n').lstrip().replace('\n  ', '\n' + indent) + '\n'
NEW_CLASSES = {}

def rewrite_literals(code, f, lt):
    def kind_of(e):
        en = expr_entity(e, f, lt)
        if en is None: return None
        if en[0] == 'const': return CONST_ENT[en[1]][0]
        return ENT.get(en)
    def rep_assign(m):
        l, op, r = m.group(1), m.group(2), m.group(3)
        kl, kr = kind_of(l), kind_of(r)
        after = m.string[m.end():].lstrip()
        if after and after[0] in '-+*/&|^%<>': return m.group(0)   # the literal is an operand of word arithmetic, not the value
        if kl in ('f', 'd') and re.match(r'^(0x[0-9a-fA-F]+|\d+)$', r): return '%s %s %s' % (l, op, lit_arg(r, kl))
        if kr in ('f', 'd') and re.match(r'^(0x[0-9a-fA-F]+|\d+)$', l): return '%s %s %s' % (lit_arg(l, kr), op, r)
        return m.group(0)
    def rep_ternary(m):
        l, cond, a, b = m.group(1), m.group(2), m.group(3), m.group(4)
        k = kind_of(l)
        if k in ('f', 'd'): return '%s = %s ? %s : %s;' % (l, cond, lit_arg(a, k), lit_arg(b, k))
        return m.group(0)
    code = re.sub(r'([\w\->.\[\]]+) = ([^;?]+) \? ([\w\->.\[\]]+) : ([\w\->.\[\]]+);', rep_ternary, code)
    code = re.sub(r'([\w\->.\[\]()]+)\s*(=|==|!=)\s*(0x[0-9a-fA-F]+|[\w\->.\[\]()]+)', rep_assign, code)
    code = re.sub(r'([\w\->.\[\]]+)\s*\^=\s*0x80000000', lambda m: ('%s = -%s' % (m.group(1), m.group(1))) if kind_of(m.group(1)) == 'f' else m.group(0), code)
    code = re.sub(r'([\w\->.\[\]]+)\s*\^\s*0x80000000', lambda m: ('-%s' % m.group(1)) if kind_of(m.group(1)) == 'f' else m.group(0), code)
    code = re.sub(r'([\w\->.\[\]]+)\s*&\s*0x7fffffff', lambda m: ('Math::fabsf(%s)' % m.group(1)) if kind_of(m.group(1)) == 'f' else m.group(0), code)
    def float_expr(e):   # a parenthesised expression of floats: a float literal or a float-kind operand
        return bool(re.search(r'\b\d+\.\d+f\b', e)) or any(kind_of(t) == 'f' for t in re.findall(r'[A-Za-z_][\w\->.\[\]]*', e))
    code = re.sub(r'\b((?:swv_f\w+|swv::\w+|Math::\w+)\([^()]*\))\s*&\s*0x7fffffff', lambda m: ('Math::fabsf(%s)' % m.group(1)) if m.group(1).split('(')[0] in FLOAT_RESULT or m.group(1).startswith('Math::fabsf') else m.group(0), code)
    code = re.sub(r'(?<![\w)])\(([^()]*)\)\s*&\s*0x7fffffff', lambda m: ('Math::fabsf(%s)' % m.group(1)) if float_expr(m.group(1)) else m.group(0), code)
    code = re.sub(r'\(([\w\->.\[\]]+) & 0x80000000\) != 0 && \(Math::fabsf\(\1\)\) != 0', lambda m: '%s < 0' % m.group(1) if kind_of(m.group(1)) == 'f' else m.group(0), code)
    code = re.sub(r'\(([\w\->.\[\]]+) & 0x80000000\) == 0 \|\| \(Math::fabsf\(\1\)\) == 0', lambda m: '%s >= 0' % m.group(1) if kind_of(m.group(1)) == 'f' else m.group(0), code)
    rk = ENT.get(('ret', f.name))
    if rk in ('f', 'd'): code = re.sub(r'\breturn (0x[0-9a-fA-F]+|\d+);', lambda m: 'return %s;' % lit_arg(m.group(1), rk), code)
    return code

def rewrite_float_bits(code, f, lt):
    """bit operations on float locals: the sign flip (x ^ 0x80000000 -> -x), the representation's fields (Math::floatBits),
       a float built from bits (Math::floatFromBits)"""
    fv = set(v for v in lt if ENT.get(('var', f.name, v)) == 'f' or lt[v] == 'float')
    if not fv: return code
    alt = '|'.join(re.escape(v) for v in fv)
    code = re.sub(r'(?<![\w.])(%s) \^ 0x80000000\b' % alt, r'-\1', code)
    code = re.sub(r'(?<![\w.])(\w+(?:::\w+)?\([^()]*\b(?:%s)\b[^()]*\)) \^ 0x80000000\b' % alt, r'-\1', code)
    code = re.sub(r'(?<![\w)\]])\(([^()]*\b(?:%s)\b[^()]*)\) \^ 0x80000000\b' % alt, r'-(\1)', code)
    code = re.sub(r'(?<![\w)\]])\(((?:[^()]|\([^()]*\))*(?:\(float\)|\d\.\d+(?:e[-+]?\d+)?f\b)(?:[^()]|\([^()]*\))*)\) \^ 0x80000000\b', r'-(\1)', code)
    code = re.sub(r'(?<![\w.])(%s) ([&|]) (0x[0-9a-f]+|\d+)\b' % alt, r'Math::floatBits(\1) \2 \3', code)
    code = re.sub(r'(?<![\w.])(%s) (<=|<|>=|>|==|!=) (0x[0-9a-f]{7,8})\b' % alt, r'Math::floatBits(\1) \2 \3', code)
    code = re.sub(r'\(([^()]+)\) << (\d+) >> (\d+)', lambda m: '(%s) << %s >> %s' % (re.sub(r'(?<![\w.])(%s)\b' % alt, r'Math::floatBits(\1)', m.group(1)), m.group(2), m.group(3)), code)
    def felem(m):   # a float array element (a Vec3 component, a matrix element, a float[] local) masked
        e = m.group(1)
        t = expr_type(e, f, lt)
        bm = re.match(r'^(\w+)\[', e)
        if bm and ENT.get(('var', f.name, bm.group(1))) == 'f': t = 'float'
        if (t or '').replace('const ', '') != 'float' and not re.match(r'^\(&[\w\->.]+->x\)\[', e) and not re.search(r'(?:->|\.)m\[[^\]]+\]$', e): return m.group(0)
        return '(Math::floatBits(%s) %s %s)' % (e, m.group(2), m.group(3))
    code = re.sub(r'((?:\(&[\w\->.]+\)|[\w\->.]+)\[[^\[\]]+\]) ([&|]) (0x[0-9a-f]{6,8})\b', felem, code)
    code = re.sub(r'\b(swv_f\w+\((?:[^()]|\([^()]*\))*\)) & 0x7fffffff\b', r'Math::fabsf(\1)', code)
    code = re.sub(r'(?<![\w>.])\(((?:[^()]|\([^()]*\))*(?:\(&\w+->x\)\[|\b(?:%s)\b)(?:[^()]|\([^()]*\))*)\) & 0x7fffffff\b' % alt, r'Math::fabsf(\1)', code)
    def fcomp(m):   # |x| and -x in place
        e, op = m.group(1), m.group(2)
        t = expr_type(e, f, lt)
        bm = re.match(r'^(\w+)\[', e)
        if bm and (ENT.get(('var', f.name, bm.group(1))) == 'f' or bm.group(1) in fv): t = 'float'
        if t != 'float': return m.group(0)
        return '%s = Math::fabsf(%s);' % (e, e) if op == '&' else '%s = -%s;' % (e, e)
    code = re.sub(r'((?:\(&[\w\->.]+\)|[\w\->.]+)\[[^\[\]]+\]) ([&^])= (?:0x7fffffff|0x80000000);', fcomp, code)
    return code
def float_bits_return(code, f, lt):
    """a float-returning function returning the representation (fields of it, or an integer expression): Math::floatFromBits"""
    try: rt_ = method_ret(f) if f.kind in ('method', 'virtual', 'static', 'free', 'wrapper') else ret_type(f)
    except Exception: rt_ = None
    rk_ = kind_of_type(rt_)
    if rk_ not in ('f', 'i'): return code
    def fret(m):
        e = m.group(1); k = num_kind(e, f, lt)
        if rk_ == 'f' and k == 'i': return 'return %s;' % as_float(e, f, lt)
        if rk_ == 'i' and k == 'f': return 'return Math::floatBits(%s);' % e
        return m.group(0)
    return re.sub(r'return ([^;{}]+);', fret, code)
def rewrite_words(code, f, lt):
    """the two-word 64-bit macros of the C tree (common.h) on native long long locals; a float64 local keeps the
       Math:: word forms of the fdlibm code"""
    types = dict(lt)
    def t_of(v): return types.get(re.sub(r'\[.*', '', v.strip()), '')
    def is64(v): return t_of(v) in ('uint64', 'int64', '')   # an undeclared word pair is a 64-bit local too
    def macro(name, fn):
        nonlocal code
        pos = 0
        while True:
            m = re.compile(r'\b%s\(' % name).search(code, pos)
            if not m: return
            close = match_paren(code, m.end() - 1)
            args = [a.strip() for a in split_args(code[m.end():close])]
            r = fn(args)
            if r is None: pos = close; continue
            code = code[:m.start()] + r + code[close + 1:]; pos = m.start() + len(r)
    def make(a):
        dst, hi, lo = a
        km = re.match(r'^(\w+)_HIGH_WORD$', hi); kl = re.match(r'^(\w+)_LOW_WORD$', lo)
        if is64(dst):
            if km and kl and km.group(1) == kl.group(1) and km.group(1) in DOUBLE_CONSTS:
                l_, h_ = DOUBLE_CONSTS[km.group(1)]; return '%s = 0x%x' % (dst, (h_ << 32) | l_)
            return '%s = ((uint64)(%s) << 32 | (%s))' % (dst, hi, lo)
        if km and kl and km.group(1) == kl.group(1) and km.group(1) in DOUBLE_CONSTS: return '%s = %s' % (dst, km.group(1))
        return '%s = Math::fromWords(%s, %s)' % (dst, hi, lo)
    macro('MAKE_WORDS', make)
    macro('MULTIPLY_WORDS', lambda a: '%s = (uint64)(%s) * (%s)' % (a[0], a[1], a[2]))
    macro('MULTIPLY_SIGNED_WORDS', lambda a: '%s = (int64)(int32)(%s) * (int32)(%s)' % (a[0], a[1], a[2]))
    macro('ADD_WORDS', lambda a: '%s = %s + %s' % (a[0], a[1], a[2]))
    macro('SUBTRACT_WORDS', lambda a: '%s = %s - %s' % (a[0], a[1], a[2]))
    macro('SUBTRACT_WORD', lambda a: '%s -= %s' % (a[0], a[1]))
    macro('SHIFT_LEFT_WORDS', lambda a: '%s = %s << %s' % (a[0], a[1], a[2]))
    macro('FIXED_PRODUCT', lambda a: '(int32)(%s >> 16)' % a[0])
    code = re.sub(r'\(void\)(\w+ = )', r'\1', code)
    # the two words of a shift written out: x.low = y.low >> n | y.high << (32 - n); x.high = y.high >> n  ->  x = y >> n
    code = re.sub(r'(\w+)\.low = (\w+)\.low >> (\d+) \| \(uint32\)\2\.high << (\d+);\s*\1\.high = \2\.high >> \3;',
                  lambda m: '%s = %s >> %s;' % (m.group(1), m.group(2), m.group(3)) if int(m.group(3)) + int(m.group(4)) == 32 else m.group(0), code)
    code = re.sub(r'\(int32\)\((\w+)\.low >> (\d+) \| \(uint32\)\1\.high << (\d+)\)',
                  lambda m: '(int32)(%s >> %s)' % (m.group(1), m.group(2)) if int(m.group(2)) + int(m.group(3)) == 32 else m.group(0), code)
    pos = 0   # a 64-bit call's result's words
    while True:
        m = re.compile(r'\)\.(low|high)\b').search(code, pos)
        if not m: break
        start = match_paren_back(code, m.start())
        cs = re.search(r'[\w:]+$', code[:start])
        if cs is None: pos = m.end(); continue
        call = code[cs.start():m.start() + 1]
        rep_ = ('(uint32)%s' if m.group(1) == 'low' else '(uint32)(%s >> 32)') % call
        code = code[:cs.start()] + rep_ + code[m.end():]; pos = cs.start() + len(rep_)
    def high_store(m):
        v, op, e = m.group(1), m.group(2), m.group(3)
        if not is64(v): return m.group(0)
        if op == '-=': return '%s -= (uint64)(%s) << 32;' % (v, e)
        if op == '+=': return '%s += (uint64)(%s) << 32;' % (v, e)
        return m.group(0)
    code = re.sub(r'([\w\[\]]+)\.high (-=|\+=) ([^;]+);', high_store, code)
    code = re.sub(r'([\w\[\]]+)\.high = ([^;]+);', lambda m: m.group(0) if t_of(m.group(1)) == 'float64' else '%s = ((uint64)(%s) << 32) | (uint32)%s;' % (m.group(1), m.group(2), m.group(1)), code)
    code = re.sub(r'([\w\[\]]+)\.low = ([^;]+);', lambda m: m.group(0) if t_of(m.group(1)) == 'float64' else '%s = (%s & ~(uint64)0xffffffff) | (uint32)(%s);' % (m.group(1), m.group(1), m.group(2)), code)
    code = re.sub(r'\(int32\)([\w\[\]]+)\.high < 0', lambda m: '(int64)%s < 0' % m.group(1) if is64(m.group(1)) else m.group(0), code)
    code = re.sub(r'([\w\[\]]+)\.high\b', lambda m: 'Math::highWord(%s)' % m.group(1) if t_of(m.group(1)) == 'float64' else '(uint32)(%s >> 32)' % m.group(1), code)
    code = re.sub(r'([\w\[\]]+)\.low\b', lambda m: 'Math::lowWord(%s)' % m.group(1) if t_of(m.group(1)) == 'float64' else '(uint32)%s' % m.group(1), code)
    return code
def match_paren_back(code, close):
    """the index of the `(` matching the `)` at close"""
    depth = 0; i = close
    while i >= 0:
        if code[i] == ')': depth += 1
        elif code[i] == '(':
            depth -= 1
            if depth == 0: return i
        i -= 1
    raise ValueError('unbalanced')

def fix_addresses(code, f, lt):
    """`obj + off` / `obj + i * size + off` as a value: the address of the field there; `(Matrix4 *)m` of a matrix member:
       its address; `== (uint8 *)-1` against a classed pointer: that class's sentinel"""
    def addr(m):
        v, idx, sz, off = m.group(1), m.group(2), m.group(3), int(m.group(4), 0)
        cls = f.cls if v in self_names(f) else class_of(f, v)
        if cls is None or var_scale(f, v, lt) != 1: return m.group(0)
        o, fi, inner = field_at(cls, off)
        if (fi is None or inner != 0) and idx: return '(uint8 *)%s + %s * %s + %s' % (v, idx, sz, m.group(4))
        if fi is None or inner != 0: return m.group(0)
        base = ('this->' if shadowed(f, fi.name, lt) else '') if v in self_names(f) else v + '->'
        if idx:
            es = (CLASSES[fi.member].size if fi.member else elem_size(fi.ctype)) or 4
            if int(sz, 0) != es or fi.count == 1: return '(uint8 *)%s + %s * %s + %s' % (v, idx, sz, m.group(4))   # byte steps from the object
            return '&%s%s[%s]' % (base, fi.name, idx)
        return '&%s%s' % (base, fi.name) if fi.count == 1 else fi.name if not base else base + fi.name
    code = re.sub(r'(?<=[(,= ])(\w+) \+ (?:(\w+) \* (0x[0-9a-f]+|\d+) \+ )?(0x[0-9a-f]+|\d+)(?=[,);])', addr, code)
    def elem_addr(m):   # &a[n] + i * size -> &a[n + i]
        base, n, i, sz = m.group(1), m.group(2), m.group(3), int(m.group(4), 0)
        t = expr_type(base + '[0]', f, lt)
        if t is None or t.endswith('*'): return m.group(0)
        es = CLASSES[t].size if t in CLASSES else elem_size(t)
        return '&%s[%s]' % (base, i if n == '0' else '%s + %s' % (n, i)) if es == sz else m.group(0)
    code = re.sub(r'&([\w\->.]+)\[(\d+)\] \+ (\w+) \* (0x[0-9a-f]+|\d+)\b', elem_addr, code)
    def arith(m):
        v = m.group(1)
        if v in self_names(f) or class_of(f, v) is None or var_scale(f, v, lt) != 1: return m.group(0)
        return '(uint8 *)%s + %s * %s' % (v, m.group(2), m.group(3))
    code = re.sub(r'(?<![\w>.])(\w+) \+ (\w+) \* (0x[0-9a-f]+|\d+)\b(?! \+ (?:0x[0-9a-f]+|\d+))', arith, code)
    def mcast(m):
        t = expr_type(m.group(3), f, lt)
        if t is not None and t.replace('const ', '') == m.group(2): return '&' + m.group(3)
        return m.group(0)
    code = re.sub(r'\((?:const )?(Matrix4|Vec3) \*\)([\w\->.\[\]]+)(?![\w(\[])', lambda m: mcast(re.match(r'(\((?:const )?(\w+) \*\))(.*)', m.group(0))), code)
    def sentinel(m):
        cls = class_of(f, m.group(1)) if m.group(1) != 'this' else f.cls
        return '%s %s (%s *)-1' % (m.group(1), m.group(2), cls) if cls else m.group(0)
    code = re.sub(r'\b(\w+) (==|!=|=) \(uint8 \*\)-1\b', sentinel, code)
    return code

def rewrite_error_frames(code, f):
    """`uint8 frame[136]` + swv_setjmp(swv_TryPush((int)frame)) / swv_TryArm((int)frame): an ErrorFrame local"""
    for v in re.findall(r'^\s+uint8 (\w+)\[136\];', code, re.M):
        code = re.sub(r'^(\s+)uint8 %s\[136\];' % v, r'\1ErrorFrame %s;' % v, code, flags=re.M)
        code = re.sub(r'\(int\)%s\b' % v, '&' + v, code)
        code = re.sub(r'\b(tryPush|tryArm)\(%s\)' % v, r'\1(&%s)' % v, code)
        code = re.sub(r'\(ErrorFrame \*\)%s\b' % v, '&' + v, code)
    code = re.sub(r'swv_setjmp\(\(uint32 \*\)(swv::tryPush\(&\w+\))\)', r'swv_setjmp(\1->env)', code)
    return code

def rewrite_math_words(code, f):
    """the fdlibm routines: the words of a double through Math::highWord / lowWord / fromWords"""
    def make(m):
        dst, hi, lo = [a.strip() for a in split_args(m.group(1))]
        km = re.match(r'^(\w+)_HIGH_WORD$', hi); kl = re.match(r'^(\w+)_LOW_WORD$', lo)
        if km and kl and km.group(1) == kl.group(1) and km.group(1) in DOUBLE_CONSTS: return '%s = %s' % (dst, km.group(1))
        return '%s = Math::fromWords(%s, %s)' % (dst, hi, lo)
    pos = 0
    while True:
        m = re.compile(r'MAKE_WORDS\(').search(code, pos)
        if not m: break
        close = match_paren(code, m.end() - 1)
        rep = make(re.match(r'(.*)', code[m.end():close], re.S))
        code = code[:m.start()] + rep + code[close + 1:]; pos = m.start() + len(rep)
    code = re.sub(r'return (\w+) = (\w+);', r'return \2;', code)
    code = re.sub(r'([\w\[\]]+)\.high \^= 0x80000000;', r'\1 = -\1;', code)
    code = re.sub(r'([\w\[\]]+)\.high = ([^;]+);', r'\1 = Math::fromWords(\2, Math::lowWord(\1));', code)
    code = re.sub(r'([\w\[\]]+)\.low = ([^;]+);', r'\1 = Math::fromWords(Math::highWord(\1), \2);', code)
    code = re.sub(r'DOUBLE_HIGH_WORD\(([^()]*)\)', r'Math::highWord(\1)', code)
    code = re.sub(r'DOUBLE_LOW_WORD\(([^()]*)\)', r'Math::lowWord(\1)', code)
    code = re.sub(r'([\w\[\]]+)\.high\b', r'Math::highWord(\1)', code)
    code = re.sub(r'([\w\[\]]+)\.low\b', r'Math::lowWord(\1)', code)
    code = re.sub(r'DOUBLE_IS_NAN\((\w+)\)', r'(\1 != \1)', code)
    code = re.sub(r'\(const double \*\)(\w+)', r'\1', code)
    return code

def rewrite_types(code, f, lt):
    """local declarations: the classed pointers, the float-typed words, float64 -> double"""
    def decl(m):
        line = m.group(0)
        t = m.group(1); names = m.group(2)
        vs = [re.sub(r'\[.*', '', v.strip().lstrip('* ')) for v in names.split(',')]
        rt_ = getattr(f, 'retype', {})
        if len(vs) == 1 and vs[0] in rt_:
            nt = rt_[vs[0]]
            return re.sub(r'^(\s+)(?:const )?(?:struct )?[A-Za-z_]\w*(?: \*+)?\s+\**', lambda mm: mm.group(1) + nt + ('' if nt.endswith('*') else ' '), line, count=1)
        kinds = set(ENT.get(('var', f.name, v)) for v in vs); kinds.discard(None)
        clss = set(CLASSOF.get((f.name, v)) for v in vs); clss.discard(None)
        if TRACE == f.name: print('---- rewrite_types decl', repr(line), vs, kinds, clss, rt_)
        if len(kinds) > 1 or len(clss) > 1: warn('mixed declaration', f.name, line.strip()); return line
        if clss:
            cls = clss.pop()
            if t.strip().endswith('*') and t.count('*') == 1:
                nt = cpp_type(t.strip(), None, cls)
                if nt == t.strip() and cls in CLASSES and not CLASSES[cls].table and not has_iface(cls):   # a plain struct seen through its words
                    nt = ('const ' if t.strip().startswith('const ') else '') + cls + ' *'
                    line = re.sub(r'= (&[^;]+);', lambda mm: '= (%s)%s;' % (nt, mm.group(1)), line)
                line = re.sub(r'= \((?:const )?(?:uint32|int32|uint8|uint16|int|void) \*\)(?=[(&\w])', '= (%s)' % nt, line)
                return line.replace(t.strip(), nt + ' ' if not nt.endswith('*') else nt, 1).replace('* *', '*')
            if names.strip().startswith('*') and not t.strip().endswith('*'):
                nt = cpp_type(t.strip() + ' *', None, cls)
                return re.sub(r'^(\s+)(?:const )?[A-Za-z_]\w*\s+\*', lambda mm: mm.group(1) + nt, line, count=1)
            return line
        if kinds: return line.replace(t.strip(), cpp_type(t.strip(), kinds.pop()), 1)
        return line
    rt_ = getattr(f, 'retype', {})
    code = re.sub(r'^([ \t]+)(?:const )?\w+ \*const \*(\w+)\b', lambda m: '%s%s%s' % (m.group(1), rt_[m.group(2)], m.group(2)) if m.group(2) in rt_ and rt_[m.group(2)].endswith('*') else m.group(0), code, flags=re.M)   # `T *const *v`: its settled type
    code = re.sub(r'^([ \t]+(?:const )?(?:struct )?(?!(?:else|return|case|goto|delete|new)\b)[A-Za-z_]\w*(?: \*+)?)[ \t]+(\**[A-Za-z_]\w*(?:\[[^\]]*\])?(?:\s*,\s*\**\s*[A-Za-z_]\w*(?:\[[^\]]*\])?)*)\s*(;|=)', decl, code, flags=re.M)
    for v in holders_of(f):   # a cleanup holder local: CleanupHolder<T>
        hc = CLASSOF.get((f.name, v)) or 'RootObject'
        def hdecl(m):
            init = m.group(3)
            if init is not None: init = re.sub(r'^\((?:const )?(?:uint8|uint32|int32|void) \*+\)', '', init.strip())
            return '%sCleanupHolder<%s> %s%s;' % (m.group(1), hc, v, '(%s)' % init if init is not None else '')
        code = re.sub(r'^(\s+)(?:const )?[\w:]+(?: \*+)? \**%s(?: = ([^;]+))?;' % re.escape(v), lambda m: hdecl((m.group(1), None, m.group(2))) if False else hdecl(type('M', (), {'group': lambda self, i, m=m: (m.group(1), None, m.group(2))[i - 1]})()), code, count=1, flags=re.M)
    code = re.sub(r'\bfloat64\b', 'double', code)
    code = re.sub(r'\(undefined4\)', '(uint32)', code)
    code = re.sub(r'\bstruct (\w+) \*', r'\1 *', code)
    for c in CLASSES.values():
        if c.struct: code = re.sub(r'\b%s\b' % c.struct, c.name, code)
    return code

def drop_unused_locals(code, f):
    def rep(m):
        name = m.group(2).lstrip('*')
        if len(re.findall(r'(?<![\w>.])%s\b' % re.escape(name), code)) == 1: return ''
        return m.group(0)
    return re.sub(r'\n(\s+(?:const )?(?!return\b|goto\b|delete\b|else\b|break\b|continue\b)[A-Za-z_]\w*(?: \*+)?\s+)(\**[A-Za-z_]\w*)(\[[^\]]*\])?;[^\n]*', rep, code)
def drop_write_only(code, f):
    """a local that is only ever assigned (never read): every assignment goes (with no call in its value)"""
    names = set(m.group(1) for m in re.finditer(r'\n\s+(?:const )?(?!(?:return|goto|delete|throw|else|case)\b)[A-Za-z_][\w:]*(?: \*+)? \**(\w+)(?: = [^;]+)?;', code))
    names -= set(n for t, n in f.params)
    for v in names:
        total = len(re.findall(r'(?<![\w>.])%s\b' % re.escape(v), code))
        writes = len(re.findall(r'(?<![\w>.])%s = (?!=)' % re.escape(v), code))
        decl = re.search(r'\n\s+(?:const )?[A-Za-z_][\w:]*(?: \*+)? \**%s(?: = [^;]+)?;' % re.escape(v), code)
        init = 1 if decl and ' = ' in decl.group(0) else 0
        if total - writes - 1 + init != 0 or writes == 0: continue
        def rhs_pure(r): return not re.search(r'[\w>\]]\s*\(', r) and '++' not in r and '--' not in r
        code = re.sub(r'\n[ \t]+%s = ([^;]+);[^\n]*' % re.escape(v), lambda m: '' if rhs_pure(m.group(1)) else m.group(0), code)
        code = re.sub(r'\n([ \t]+(?:const )?[A-Za-z_][\w:]*(?: \*+)? \**%s) = ([^;]+);' % re.escape(v), lambda m: '\n%s;' % m.group(1) if rhs_pure(m.group(2)) else m.group(0), code)
        code = re.sub(r'\(%s = ([^,;()]+(?:\([^()]*\))?[^,;()]*), ?([^;]*?)\)' % re.escape(v), lambda m: '(%s)' % m.group(2) if rhs_pure(m.group(1)) else m.group(0), code)
    return code
def holders_of(f):
    """the locals the function uses as cleanup holders"""
    return set(re.findall(r'swvCleanupHolder_\w+\(&(\w+)', CODE[f.name]))
def rewrite_holders(code, f):
    """swvCleanupHolder_Release*(&v) -> v.release(); swvCleanupHolder_Destroy*(&v, 0) -> v.destroy()"""
    code = re.sub(r'swvCleanupHolder_Release\w*\(&(\w+)\)', r'\1.release()', code)
    def dest(m):
        if m.group(2).strip() != '0': warn('holder destroyed with a flag', f.name, m.group(0))
        return '%s.destroy()' % m.group(1)
    code = re.sub(r'swvCleanupHolder_Destroy\w*\(&(\w+), ?([^)]*)\)', dest, code)
    return code
def rewrite_struct_locals(code, f, lt):
    """`uint32 m[17]` / `float v[3]` locals the helpers take as a Matrix4 / Vec3: the struct itself"""
    for m in list(re.finditer(r'^(\s+)(?:uint32|int32|float) (\w+)\[(\d+)\];[^\n]*$', code, re.M)):
        name, n = m.group(2), int(m.group(3)); cls = class_of(f, name)
        if cls not in HAND_LAYOUT or (n * 4) % CLASSES[cls].size != 0: continue
        size = CLASSES[cls].size; count = n * 4 // size; words = size // 4
        q = re.escape(name)
        def elem(k):
            """word k of the array: `name.field` / `name[i].field`"""
            r = field_ref('', cls, (k % words) * 4, f, 4, True, sub=True)
            if r is None: return None
            return '%s.%s' % (name, r) if count == 1 else '%s[%d].%s' % (name, k // words, r)
        def idx(mm):
            r = elem(int(mm.group(1), 0))
            return r if r else mm.group(0)
        code = code.replace(m.group(0), '%s%s %s%s;' % (m.group(1), cls, name, '[%d]' % count if count > 1 else ''), 1)
        code = re.sub(r'\n[ \t]*swv_vec_(?:ctor|dtor)\([^;]*\b%s\b[^;]*;[^\n]*' % q, '', code)   # the compiler's array construction
        if count > 1: code = re.sub(r'(?<![\w>.])%s \+ (\w+) \* %d\b' % (q, words), r'&%s[\1]' % name, code)
        code = re.sub(r'(?<![\w>.])%s\[(0x[0-9a-f]+|\d+)\]' % q, idx, code)
        def plus(mm):
            k = int(mm.group(1), 0)
            if count > 1 and k % words == 0: return '&%s[%d]' % (name, k // words)
            r = elem(k)
            return '&' + r if r else mm.group(0)
        code = re.sub(r'(?<![\w>.])%s \+ (0x[0-9a-f]+|\d+)\b' % q, plus, code)
        if count == 1:
            code = re.sub(r'(?<![\w>.&])%s\b(?![\[.(\w])' % q, '&' + name, code)   # the struct as a pointer
            code = re.sub(r'^(\s+)%s &%s;' % (cls, q), r'\1%s %s;' % (cls, name), code, count=1, flags=re.M)
            lt[name] = cls
        else:
            lt[name] = cls + '[]'; CLASSOF.pop((f.name, name), None)   # an array of structs: no longer an object
    return code
def rewrite_iface_adjust(code, f):
    """the compiler's sub-object adjustments: `if (x != NULL) x += 4;` (to the RootInterface part) and `-= 4` (back),
       `x != NULL ? x + 4 : NULL` -> x (a C++ pointer conversion adjusts, and keeps NULL)"""
    def ok(v):
        c = class_of(f, v)
        return c is not None and (has_iface(c) or c == 'RootInterface')
    code = re.sub(r'\n[ \t]+if \((\w+) != NULL\)\s+\1 [+-]= 4;[^\n]*', lambda m: '' if ok(m.group(1)) else m.group(0), code)
    code = re.sub(r'(?<![\w>.])(\w+) != NULL \? (?:\([\w \*]+\))?\1 [+-] 4 : NULL', lambda m: m.group(1) if ok(m.group(1)) else m.group(0), code)
    code = re.sub(r'\n[ \t]+(\w+) [+-]= 4;[^\n]*', lambda m: '' if ok(m.group(1)) else m.group(0), code)
    aliases = {}
    def alias(m):   # `uint8 *part = obj;` stepped to the RootInterface part (`if (part != NULL) part += 4;`): obj itself
        v, o = m.group(1), m.group(2)
        c = f.cls if o in self_names(f) else class_of(f, o)
        if c is None or not has_iface(c) or not re.search(r'\n\s+if \(%s != NULL\)\s+%s \+= 4;' % (v, v), code): return m.group(0)
        if re.search(r'&%s\b' % v, code): return m.group(0)   # its address taken (an array of interface parts): kept
        aliases[v] = o
        return ''
    code = re.sub(r'\n[ \t]+uint8 \*(\w+) = (?:\(uint8 \*\))?(\w+);[^\n]*', alias, code)
    for v, o in aliases.items():
        code = re.sub(r'\n[ \t]+if \(%s != NULL\)\s+%s \+= 4;[^\n]*' % (v, v), '', code)
        code = re.sub(r'(?<![\w>.])%s\b' % v, o, code)
    def part(m):   # x = (T *)(obj + 4) with obj an interface object and x never stepped: the object's RootInterface part
        v, o = m.group(1), m.group(2)
        c = f.cls if o in self_names(f) else class_of(f, o)
        if not (ok(v) or (c is not None and has_iface(c))): return m.group(0)
        if re.search(r'(?<![\w>.])%s(?: [-+] |\[| [-+]= )' % re.escape(v), code): return m.group(0)
        return '%s = %s;' % (v, o)
    code = re.sub(r'(?<![\w>.])(\w+) = \((?:int32|uint32|uint8) \*\)\((\w+) \+ 4\);', part, code)
    return code
def drop_dead_assignments(code, f):
    """`words = (uint32 *)object;` / `vtable = *(int32 *)obj;` whose variable has no other use"""
    def uses(name):
        n = len(re.findall(r'(?<![\w>.])%s\b' % re.escape(name), code))
        if re.search(r'\n\s+(?:const )?[A-Za-z_][\w:]*(?: \*+)? \**%s;' % re.escape(name), code): n -= 1
        return n
    lt_ = local_types(f)
    def rep(m):
        name = m.group(1)
        if name not in lt_ and not re.search(r'\n\s+(?:const )?[A-Za-z_][\w:]*(?: \*+)? \**%s\b' % re.escape(name), code): return m.group(0)   # a member
        if uses(name) == 1: return ''
        return m.group(0)
    code = re.sub(r'\n\s+(?:(?:const )?[A-Za-z_]\w*(?: \*+)? \**)?(\w+) = \((?:const )?(?:uint32|int32|uint8|uint16) \*\)\w+;[^\n]*', rep, code)
    code = re.sub(r'\n\s+(?:(?:const )?[A-Za-z_]\w*(?: \*+)? \**)?(\w+) = \*\(int32 \*\)\(?\w+(?: \+ 4)?\)?;[^\n]*', rep, code)
    code = re.sub(r'\n\s+(?:(?:const )?[A-Za-z_]\w*(?: \*+)? \**)?(\w+) = \*\(int32 \*\)\*\(uint8 \*\*\)\(\w+ \+ (?:0x[0-9a-f]+|\d+)\);[^\n]*', rep, code)
    code = re.sub(r'\((\w+) = (?:\*\((?:const )?int32 \*\)|\*)[^,;]+, ?([^;]*?)\)', lambda m: '(%s)' % m.group(2) if uses(m.group(1)) == 1 else m.group(0), code)
    code = re.sub(r'\n\s+(?:(?:const )?[A-Za-z_]\w*(?: \*+)? \**)?(\w+) = \*\((?:const )?int32 \*\)[^;]+;[^\n]*', rep, code)
    code = re.sub(r'\n\s+(?:(?:const )?[A-Za-z_]\w*(?: \*+)? \**)?(\w+) = \*\w+;[^\n]*', rep, code)
    code = re.sub(r'\n\s+(?:uint32 )?(\w+) = \(uint32\)[\w:&~]+;[^\n]*', rep, code)
    code = re.sub(r'\n\s+(?:uint32 )?(\w+) = \(uint32\)VTABLE_[0-9A-F]+(?: \+ (?:0x[0-9a-f]+|\d+))?;[^\n]*', rep, code)
    return code

BARE_NAMES = re.compile(r'(?<![\w>.:])(' + '|'.join(sorted((n for n in FUNCS if FUNCS[n].kind not in ('drop',)), key=len, reverse=True)) + r')\b(?!\s*\()')
def fix_bare_names(code):
    def rep(m):
        g = FUNCS[m.group(1)]
        if g.kind == 'math': return 'Math::' + MATH_NAMES[g.name]
        if g.kind in ('method', 'virtual', 'static', 'ctor', 'dtor', 'vdtor'): return '&' + cpp_name(g) if g.kind in ('method', 'virtual', 'static') else cpp_name(g)
        return cpp_name(g)
    return BARE_NAMES.sub(rep, code)
def mask(text):
    parts = []; out = []
    for is_code, t in segments(text):
        if is_code: out.append(t)
        else: out.append('\x01%d\x01' % len(parts)); parts.append(t)
    return ''.join(out), parts
def unmask(code, parts):
    return re.sub(r'\x01(\d+)\x01', lambda m: parts[int(m.group(1))], code)

def fix_assign_casts(code, f, lt):
    """`x = e;` with x an object pointer of a class e's class derives from (or the reverse): the cast C hid"""
    def deref_store(m):
        pre = code[:m.start()]
        return pre.endswith('*') and (not re.search(r'\w \*+\Z', pre) or re.search(r'\b(?:return|else|case \w+:)\s*\*+\Z', pre))
    def rep(m):
        lhs, rhs = m.group(1), m.group(2)
        lt_ = expr_type(lhs, f, lt)
        if TRACE == f.name: print('---- assign rep', repr(lhs), lt_, repr(rhs))
        if lt_ and '(*)' in lt_: return '%s = %s;' % (lhs, re.sub(r'^\((?:uint32|int32)\)', '', rhs.strip()))
        if lt_ in ('int32', 'uint32') and expr_class(rhs.strip(), f, lt) and not CAST.match(rhs.strip()): return '%s = (%s)%s;' % (lhs, lt_, rhs.strip())
        if lt_ is None or not lt_.endswith('*'): return m.group(0)
        lc = lt_.replace('const ', '').rstrip('* ').strip()
        if lc not in CLASSES or lt_.count('*') != 1: return m.group(0)
        r = strip_casts(rhs).strip() if CAST.match(rhs.strip()) and CAST.match(rhs.strip()).group(0).strip('() ').rstrip('* ').replace('const ', '').strip() in ('uint8', 'uint32', 'int32', 'void', 'uint16', 'float', 'int') else rhs.strip()
        rc = expr_class(r, f, lt)
        if r.endswith(')') and not CAST.match(r):
            ct_ = call_type(r, f, lt)
            if ct_ is not None:
                cc_ = ct_.replace('const ', '').rstrip('* ').strip()
                rc = cc_ if cc_ in CLASSES and ct_.count('*') == 1 else None
        if r in ('NULL', '0'): return '%s = %s;' % (lhs, r)
        if rc == lc or (rc and is_sub(rc, lc)): return '%s = %s;' % (lhs, r)
        if rc and is_sub(lc, rc): return '%s = static_cast<%s *>(%s);' % (lhs, lc, paren_if_needed(r))
        rt = expr_type(r, f, lt)
        if rt is not None and rt.replace('const ', '') == lc + ' *': return '%s = %s;' % (lhs, r)
        if r.startswith('new ') or re.match(r'^static_cast<', r): return '%s = %s;' % (lhs, r)
        if rt is None and re.match(r'^[\w:]+\(.*\)$', r) and r.split('(')[0] in ('operator new',): return '%s = (%s *)%s;' % (lhs, lc, r)
        return '%s = (%s *)%s;' % (lhs, lc, paren_if_needed(r))
    def generic(m):   # other pointer / integer lvalues: the cast the listing's uint8 * hid
        lhs, rhs = m.group(1), m.group(2)
        lt_ = expr_type(lhs, f, lt); r = rhs.strip()
        if TRACE == f.name: print('---- assign generic', repr(lhs), lt_, repr(rhs), expr_type(r, f, lt))
        if deref_store(m):
            if lt_ is None or not lt_.endswith('**') or not re.match(r'^\w+$', lhs): return m.group(0)
            lt_ = lt_[:-1].strip()   # *p = x through a T **: a T *
            lc_ = lt_.replace('const ', '').rstrip('* ').strip()
            rt_ = expr_type(r, f, lt)
            if rt_ is None or _norm(rt_) == _norm(lt_) or r in ('NULL', '0') or CAST.match(r): return m.group(0)
            rc_ = rt_.replace('const ', '').rstrip('* ').strip()
            if lc_ in CLASSES and rc_ in CLASSES and rt_.count('*') == 1:
                if is_sub(rc_, lc_): return m.group(0)
                if is_sub(lc_, rc_): return '%s = static_cast<%s>(%s);' % (lhs, lt_, r)
            if rt_.endswith('*') or rt_ in INT_TYPES: return '%s = (%s)%s;' % (lhs, lt_, paren_if_needed(r))
            return m.group(0)
        if lt_ is None or '(*)' in lt_ or '[' in lt_ or r in ('NULL', '0') or r.startswith(('new ', 'operator new')) or whole_cast(r): return m.group(0)
        lc = lt_.replace('const ', '').rstrip('* ').strip()
        tern = split_ternary(r)
        if tern and lt_.endswith('*'):
            br = list(tern[1:])
            for k in (0, 1):
                b = br[k].strip()
                if b in ('NULL', '0') or CAST.match(b) or b.startswith('new ') or whole_cast(b): continue
                bt = expr_type(b, f, lt)
                if bt is None or _norm(bt) == _norm(lt_) and not (bt.startswith('const ') and not lt_.startswith('const ')): continue
                bc = _norm(bt).rstrip('*')
                if lc in CLASSES and bc in CLASSES and is_sub(bc, lc) and not bt.startswith('const '): continue
                if bt.endswith('*') or bt in INT_TYPES: br[k] = '(%s)%s' % (lt_, paren_if_needed(b))
            return '%s = %s ? %s : %s;' % (lhs, tern[0], br[0], br[1])
        if lt_ == 'float' and r.endswith(' ^ 0x80000000'): return '%s = -%s;' % (lhs, paren_if_needed(r[:-13].strip()))
        if lt_.endswith('*') and lc not in CLASSES and re.match(r'^&[\w\->.]+ \+ ', r): return '%s = (%s)%s;' % (lhs, lt_, r)   # byte steps from a field's address
        if lt_ in INT_TYPES and re.search(r' [-+*] ', r) and '(' not in r and '*(' not in r and '&' not in r:
            def ptok(mm):
                tok = mm.group(0); tt = expr_type(tok, f, lt)
                return '(%s)%s' % (lt_, tok) if tt is not None and tt.endswith('*') and '(*)' not in tt else tok
            r2 = re.sub(r'(?<![\w>.(*&])[A-Za-z_][\w\->.]*(?:\[[^\]]+\])?(?!\s*[\[(])', ptok, r)
            if r2 != r: return '%s = %s;' % (lhs, r2)
        if lt_.endswith('*') and lc not in CLASSES and re.search(r' [-+] ', r) and ' ? ' not in r and not CAST.match(r):
            toks = re.findall(r'(?<![\w>.(*&])[A-Za-z_][\w\->.]*(?:\[[^\]]+\])?(?!\s*[\[(])', r)
            if any((expr_type(tk, f, lt) or '').endswith('*') for tk in toks) and expr_type(r, f, lt) is None:
                def btok(mm):   # the pointer operands stepped in bytes
                    tk = mm.group(0); tt = expr_type(tk, f, lt)
                    return '(uint8 *)' + tk if tt is not None and tt.endswith('*') and '(*)' not in tt and _norm(tt) != 'uint8*' else tk
                r2 = re.sub(r'(?<![\w>.(*&)])[A-Za-z_][\w\->.]*(?:\[[^\]]+\])?(?!\s*[\[(])', btok, r)
                return '%s = %s;' % (lhs, r2 if _norm(lt_) == 'uint8*' else '(%s)(%s)' % (lt_, r2))   # byte arithmetic on a pointer: the listing's cast
        if lt_.replace('const ', '') == 'float *' and re.match(r'^&?[\w\->.]+$', r):
            rt0 = (expr_type(r, f, lt) or '').replace('const ', '').strip()
            if rt0 == 'Vec3 *': return '%s = &%s%sx;' % (lhs, r[1:] if r.startswith('&') else r, '.' if r.startswith('&') else '->')
            if rt0 == 'Matrix4 *': return '%s = %s%sm;' % (lhs, r[1:] if r.startswith('&') else r, '.' if r.startswith('&') else '->')
        wm = re.match(r'^([\w\->.]+) \+ (.+)$', r)
        if wm and lt_.replace('const ', '') == 'float *' and '(' not in wm.group(2):
            bt = (expr_type(wm.group(1), f, lt) or '').replace('const ', '').strip()
            if bt == 'Matrix4 *': return '%s = &%s->m[%s];' % (lhs, wm.group(1), wm.group(2))
            if bt == 'Vec3 *': return '%s = (%s)%s + %s;' % (lhs, lt_, wm.group(1), wm.group(2))
        pm = re.match(r'^([\w\->.]+) ([-+]) (\w+)$', r)
        if pm and lt_.endswith('*') and lc not in CLASSES:
            bt = expr_type(pm.group(1), f, lt)
            if bt and bt.endswith('*') and bt.replace('const ', '').rstrip('* ').strip() in CLASSES:
                return '%s = (%s)%s %s %s;' % (lhs, lt_, pm.group(1), pm.group(2), pm.group(3))   # a word pointer into the object
        rt = expr_type(r, f, lt)
        if rt is None and lt_.endswith('*'):
            plain = re.sub(r'^\*\([^()]*\*\)\(&([\w\->.\[\]]+)\)$', r'\1', r)
            if plain != r:
                pt_ = expr_type(plain, f, lt)
                if pt_ is not None and _norm(pt_) == _norm(lt_): return '%s = %s;' % (lhs, plain)
                if pt_ is not None and pt_.endswith('*'): return '%s = (%s)%s;' % (lhs, lt_, plain)
        if rt is not None and lt_.endswith('*') and rt.startswith('const ') and not lt_.startswith('const ') and _norm(rt) == _norm(lt_):
            return '%s = (%s)%s;' % (lhs, lt_, paren_if_needed(r))   # the listing's const was the parameter's, not the field's
        if lt_.endswith('*') and lc in CLASSES and lt_.count('*') == 1: return m.group(0)   # rep's
        if rt is None or re.sub(r'\bconst\b|\s', '', rt) == re.sub(r'\bconst\b|\s', '', lt_): return m.group(0)
        if lt_.endswith('*') and (rt.endswith('*') or rt in INT_TYPES):
            cm = CAST.match(r)
            if cm and cm.group(0).strip().endswith('*)') and whole_cast(r): r = strip_casts(r).strip()   # a cast of the whole value only
            return '%s = (%s)%s;' % (lhs, lt_, paren_if_needed(r))
        if lt_ in INT_TYPES and rt.endswith('*') and not CAST.match(r): return '%s = (%s)%s;' % (lhs, lt_, paren_if_needed(r))
        return m.group(0)
    def rep_bounded(m):
        if deref_store(m): return m.group(0)
        depth = 0; rhs = m.group(2)
        for i, ch in enumerate(rhs):   # a for header's third clause: the statement after its `)` is not the value
            if ch == '(': depth += 1
            elif ch == ')':
                if depth == 0:
                    inner = rep(re.match(r'([\w\->.\[\]]+) = (.*);', '%s = %s;' % (m.group(1), rhs[:i].rstrip()), re.S))
                    return inner[:-1] + rhs[i:] + ';'
                depth -= 1
        return rep(m)
    def split_comma(r):
        depth = 0
        for i, ch in enumerate(r):
            if ch in '([': depth += 1
            elif ch in ')]': depth -= 1
            elif ch == ',' and depth == 0: return r[:i], r[i + 1:]
        return r, None
    class _M(object):   # the match with its value cut at the first top-level comma
        def __init__(self, m, head): self.m, self.head = m, head
        def group(self, i=0):
            if i == 0: return '%s = %s;' % (self.m.group(1), self.head)
            return self.head if i == 2 else self.m.group(i)
        def start(self): return self.m.start()
    def tailed(fn):
        def w(m):
            head, tail = split_comma(m.group(2))
            if tail is None: return fn(m)
            mm = _M(m, head); r = fn(mm)
            return m.group(0) if r == mm.group(0) else r[:-1] + ',' + tail + ';'
        return w
    code = re.sub(r'(?<![=!<>&)\]])\b((?:swv::\w+\(\)->)?[\w\->.\[\]]+) = ([^;{}]+);', tailed(rep_bounded), code)
    code = re.sub(r'(?<![=!<>&)\]])\b((?:swv::\w+\(\)->)?[\w\->.\[\]]+) = ((?:[^;{}()]|\([^;{}]*\))+);', tailed(generic), code)
    def items_store(m):   # `((T **)a.items)[i] = x`: x cast to T when its type differs
        lhs, t, rhs = m.group(1), re.sub(r'\s+', ' ', m.group(2)).strip(), m.group(3).strip()
        if rhs in ('NULL', '0') or CAST.match(rhs) or rhs.startswith(('new ', 'static_cast')): return m.group(0)
        rt = expr_type(rhs, f, lt)
        if rt is None or _norm(rt) == _norm(t): return m.group(0)
        if rt.endswith('*') or rt in INT_TYPES: return '%s = (%s)%s;' % (lhs, t, paren_if_needed(rhs))
        return m.group(0)
    code = re.sub(r'(\(\(\(((?:const )?\w+ \*) ?\*\)[\w\->.]+\)\)\[[^\]]+\]) = ([^;{}]+);', items_store, code)
    code = re.sub(r'(\(\(((?:const )?\w+) \*\)[\w\->.]+\)\[[^\]]+\]) = ([^;{}]+);', items_store, code)
    code = re.sub(r'(\(\(\(((?:const )?\w+) \*\)[\w\->.]+\)\)\[[^\]]+\]) = ([^;{}]+);', items_store, code)
    def deref(m):   # `*(T *)(e) = x`: x cast to T when its type differs
        t, rhs = re.sub(r'\s+', ' ', m.group(1)).strip(), m.group(3).strip()
        pointee = t[:-1].strip()
        tern = split_ternary(rhs)
        if tern:
            br = list(tern[1:])
            for k in (0, 1):
                b = br[k].strip()
                if b in ('NULL', '0') or CAST.match(b): continue
                bt = expr_type(b, f, lt)
                if bt is None or _norm(bt) == _norm(pointee): continue
                if (pointee.endswith('*') and (bt.endswith('*') or bt in INT_TYPES)) or (pointee in INT_TYPES and bt.endswith('*')): br[k] = '(%s)%s' % (pointee, paren_if_needed(b))
            return '*(%s)(%s) = %s ? %s : %s;' % (t, m.group(2), tern[0], br[0], br[1])
        if rhs in ('NULL', '0') or CAST.match(rhs): return m.group(0)
        rt = expr_type(rhs, f, lt)
        if rt is None or re.sub(r'\bconst\b|\s', '', rt) == re.sub(r'\bconst\b|\s', '', pointee): return m.group(0)
        if (pointee.endswith('*') and (rt.endswith('*') or rt in INT_TYPES)) or (pointee in INT_TYPES and rt.endswith('*')):
            return '*(%s)(%s) = (%s)%s;' % (t, m.group(2), pointee, paren_if_needed(rhs))
        return m.group(0)
    code = re.sub(r'\*\(((?:const )?[\w ]+?\*+)\)\(([^;=()]+(?:\([^;=()]*\)[^;=()]*)*)\) = ([^;{}]+);', deref, code)
    return re.sub(r'\*\(((?:const )?[\w ]+?\*+)\)(\w+) = ([^;{}]+);', deref, code)

SUSPECT = []
def rename_local(f, old, new):
    """a local / parameter renamed in the function's text and in every table keyed by its name"""
    pat = re.compile(r'(?<![\w>.])%s\b' % re.escape(old))
    f.body = pat.sub(new, f.body); CODE[f.name] = pat.sub(new, CODE[f.name])
    f.params = [(t, new if n == old else n) for t, n in f.params]
    for d in (CLASSOF, SETTLED, HAND_PARAM_TYPE, WORD_ALIAS):
        if (f.name, old) in d: d[(f.name, new)] = d[(f.name, old)]
    if (f.name, old) in FIXED_CLASS: FIXED_CLASS.add((f.name, new))
    if ('var', f.name, old) in ENT: ENT[('var', f.name, new)] = ENT[('var', f.name, old)]
    if f.name in INNER and old in INNER[f.name]: INNER[f.name][new] = INNER[f.name][old]
def convert_body(f):
    for (hn, old), new in HAND_LOCAL_RENAME.items():
        if hn != f.name or not re.search(r'(?<![\w>.])%s\b' % old, f.body): continue
        f.body = re.sub(r'(?<![\w>.])%s\b' % old, new, f.body); CODE[f.name] = re.sub(r'(?<![\w>.])%s\b' % old, new, CODE[f.name])
        if (f.name, old) in CLASSOF: CLASSOF[(f.name, new)] = CLASSOF[(f.name, old)]
        if ('var', f.name, old) in ENT: ENT[('var', f.name, new)] = ENT[('var', f.name, old)]
    for (hn, v) in HAND_UNCLASS:
        if hn == f.name: CLASSOF.pop((f.name, v), None); FIXED_CLASS.discard((f.name, v))
    if f.cls:
        pnames = [n for t, n in f.params]
        for n in list(local_types(f)):
            if n in pnames or n in self_names(f) or (f.name, n) in HAND_LOCAL_RENAME or field_by_name(f.cls, n) is None: continue
            rename_local(f, n, 'the' + n[0].upper() + n[1:])
    if f.kind == 'ctor': code = rewrite_ctor(f)
    elif f.kind in ('dtor', 'vdtor'): code = rewrite_dtor(f)
    else: code = f.body
    code, parts = mask(code)
    code = re.sub(r'\(((?:const )?\w+) (\*+)const \*\)', r'(\1 \2*)', code)   # `T *const *`: the pointer's constness is the listing's
    lt = local_types(f)
    if TRACE == f.name:
        import builtins
        def tr(stage, code): print('---- after', stage); print(unmask(code, parts)); return code
    else: tr = lambda stage, code: code
    code = re.sub(r'\bWORD_HEXADECIMAL_([0-9A-F]{8})\b', lambda m: '0x' + m.group(1).lower(), code)
    code = re.sub(r'\bINTEGER_MINUS_(\d+)\b', lambda m: ERRNAMES.get(-int(m.group(1)), '-' + m.group(1)), code)
    code = re.sub(r'\bINTEGER_(\d+)\b', r'\1', code)
    code = re.sub(r'\b(FLOAT_[A-Z0-9_]+) \| \1 << 8\b', lambda m: 'Math::floatFromBits(%s | %s << 8)' % (FLOAT_HEX[m.group(1)], FLOAT_HEX[m.group(1)]) if m.group(1) in FLOAT_HEX else m.group(0), code)
    code = re.sub(r'\bFLOAT_([A-Z0-9_]+)\b', lambda m: FLOAT_DEFS.get(m.group(0), m.group(0)), code)
    code = re.sub(r'\((?:int|uint32|int32|uint8|void) \*\)0x0\b', 'NULL', code)
    code = re.sub(r'\buint\b', 'uint32', code)
    code = re.sub(r'\bundefined4\b', 'uint32', code)
    code = rewrite_div(code)   # the quotient / remainder pairs first: rewrite_words would read .high as a 64-bit half
    code = tr('rewrite_words', rewrite_words(code, f, lt)) if f.kind != 'math' else code
    code = re.sub(r'swv_fcmp_\w+\((\w+),(\w+)\);(\s*)if \(\1 <= 0x7f800000 && ', r'\3if (', code)   # not NaN, then the compare: false on NaN anyway
    code = tr('rewrite_compares', rewrite_compares(code))
    code = rewrite_div(code)
    code = rewrite_math_words(code, f) if f.kind == 'math' else code
    code = tr('rewrite_new', rewrite_new(code, f, lt))
    code = rewrite_pnative(code, f)
    code = tr('rewrite_iface_adjust', rewrite_iface_adjust(code, f))
    code = tr('rewrite_holders', rewrite_holders(code, f))
    code = tr('rewrite_struct_locals', rewrite_struct_locals(code, f, lt))
    code = fix_struct_arith(code, f)
    code = rewrite_virtual_calls(code, f)
    code = tr('rewrite_fnptr_calls', rewrite_fnptr_calls(code, f, lt))
    code = tr('rewrite_interface_calls', rewrite_interface_calls(code, f, lt))
    code = tr('rewrite_fields', rewrite_fields(code, f, lt))
    def struct_steps(m):   # `(uint32 *)block + 3` / `(T *)(block + 3)` with block a struct pointer: the field at that offset
        cst, x_, n_ = m.group(1), m.group(2), int(m.group(3), 0)
        t_ = re.sub(r'^\((?:const )?|\s*\*\)$', '', cst)
        xt = expr_type(x_, f, lt) if '->' in x_ or '.' in x_ else lt.get(x_) or expr_type(x_, f, lt)
        if xt is None or not xt.endswith('*'): return m.group(0)
        sc_ = xt.replace('const ', '').rstrip('* ').strip()
        if sc_ not in CLASSES: return m.group(0)
        o_, fi_, inner_ = field_at(sc_, n_ * elem_size(t_))
        if fi_ is None or inner_ != 0: return m.group(0)
        ft_ = field_type(fi_)
        ref = '%s->%s' % (x_, fi_.name)
        if fi_.count > 1: pass                         # an array field decays to its element pointer
        else: ref = '&' + ref
        if (fi_.count > 1 and ft_ == t_) or (fi_.count == 1 and fi_.member == t_): return ref
        return '%s%s' % (cst, ref)                     # the listing's cast kept for the caller's type
    code = re.sub(r'(\((?:const )?(?:uint32|int32|float|uint16|int16|uint8) \*\))([\w\->.]+) \+ (0x[0-9a-f]+|\d+)\b', struct_steps, code)
    f.retype = item_local_types(code, f, lt)
    f.retype.update(retype_locals(code, f, lt))
    code = tr('rewrite_struct_fields', rewrite_struct_fields(code, f, lt))
    code = tr('fix_member_index', fix_member_index(code, f, lt))
    code = tr('fix_addresses', fix_addresses(code, f, lt))
    f.retype.update(retype_locals(code, f, lt))   # the addresses are fields now: more locals settle
    code = tr('fix_struct_arith2', fix_struct_arith(code, f))
    code = tr('fix_word_steps', fix_word_steps(code, f, lt))
    # a matrix indexed by a computed element number: its m[]
    for (fn_, v_), c_ in list(CLASSOF.items()):
        if fn_ == f.name and c_ == 'Matrix4' and lt.get(v_, '').endswith('*'):
            arrow = '.' if re.search(r'^\s+Matrix4 %s;' % re.escape(v_), code, re.M) else '->'
            code = re.sub(r'(?<![\w>.])%s\[(?!(?:0x[0-9a-f]+|\d+)\])([^\]]+)\]' % re.escape(v_), lambda m: '%s%sm[%s]' % (v_, arrow, m.group(1)), code)
            if arrow == '.': code = re.sub(r'(?<![\w>.])%s->(m\[|flags\b)' % re.escape(v_), lambda m: '%s.%s' % (v_, m.group(1)), code)
    for v_, t_ in lt.items():
        if t_ == 'Matrix4':
            code = re.sub(r'(?<![\w>.])%s\[(?!(?:0x[0-9a-f]+|\d+)\])([^\]]+)\]' % re.escape(v_), lambda m: '%s.m[%s]' % (v_, m.group(1)), code)
            code = re.sub(r'(?<![\w>.])%s->(m\[|flags\b)' % re.escape(v_), lambda m: '%s.%s' % (v_, m.group(1)), code)
        if t_ == 'Vec3': code = re.sub(r'(?<![\w>.])%s\[(?!(?:0x[0-9a-f]+|\d+)\])([^\]]+)\]' % re.escape(v_), lambda m: '(&%s.x)[%s]' % (v_, m.group(1)), code)
    for (fn_, v_), c_ in list(CLASSOF.items()):   # a vector indexed by a computed component number
        if fn_ == f.name and c_ == 'Vec3' and lt.get(v_, '').endswith('*'):
            code = re.sub(r'(?<![\w>.])%s\[(?!(?:0x[0-9a-f]+|\d+)\])([^\]]+)\]' % re.escape(v_), lambda m: '(&%s->x)[%s]' % (v_, m.group(1)), code)
    code = rewrite_literals(code, f, lt)
    code = tr('rewrite_float_bits', rewrite_float_bits(code, f, lt))
    code = tr('rewrite_calls', rewrite_calls(code, f, lt))
    code = re.sub(r'^\s*SWV_VEC_DROP;\n', '', code, flags=re.M)   # swv_vec_ctor / swv_vec_dtor: the C++ constructs and destroys the elements itself
    code = re.sub(r'new \((?:\(Array \*\))?\(?&([\w\->.\[\]]+)\)?\) (\w+)\(\);\n\s*(?:\*\(uint32 \*\)\(?&?)?\1\)? = \(uint32\)(VTABLE_[0-9A-F]+)(?: \+ \d+)?;',
                  lambda m: 'new (&%s) %s();' % (m.group(1), table_cls(m.group(3)) or m.group(2)), code)   # a member's derived table after its base construction
    def member_table(m):   # no store followed: the member's declared class
        t = expr_type(m.group(1), f, lt)
        c = (t or '').replace('const ', '').strip()
        if c in CLASSES and is_sub(c, 'Array') and c != 'Array': return 'new (&%s) %s();' % (m.group(1), c)
        return m.group(0)
    code = re.sub(r'new \((?:\(Array \*\))?\(?&([\w\->.\[\]]+)\)?\) Array\(\);', member_table, code)
    def tstore(m):
        warn('vtable store left', f.name, m.group(0).strip()); return ''
    code = re.sub(r'^\s*[\w\->.\[\]]+ = \(uint32\)VTABLE_[0-9A-F]+(?: \+ \d+)?;\n', tstore, code, flags=re.M)
    code = rewrite_error_frames(code, f)
    ret_ = method_ret(f) if f.kind not in ('ctor', 'dtor', 'vdtor', 'drop', 'math') else None
    if ret_ and ret_.endswith('*'):   # the return cast is the declared type's (an override returns its base's type)
        code = re.sub(r'\breturn \((?:const )?[\w:]+ \*\)', lambda m: 'return (%s)' % ret_ if m.group(0)[7:] != '(%s)' % ret_ else m.group(0), code)
    code = fix_assign_casts(code, f, lt)
    code = re.sub(r'return \((?:const )?(?:uint8|uint32|int32|void) \*\)(\w+);', lambda m: ('return %s;' % m.group(1)) if class_of(f, m.group(1)) or (f.name, m.group(1)) in NEW_CLASSES else m.group(0), code)
    if ret_ and (ret_.endswith('*') or ret_ in INT_TYPES):
        def retcast(m):
            e = m.group(1).strip()
            if TRACE == f.name: print('---- retcast', repr(e), ret_, expr_type(e, f, lt))
            if e in ('NULL', '0') or e.startswith('(%s)' % ret_): return m.group(0)
            tern = split_ternary(e)
            if tern:
                br = list(tern[1:])
                for k in (0, 1):
                    b = br[k].strip()
                    if b in ('NULL', '0') or CAST.match(b) or whole_cast(b): continue
                    bt = expr_type(b, f, lt)
                    if bt is None or _norm(bt) == _norm(ret_): continue
                    if ret_.endswith('*') and (bt.endswith('*') or bt in INT_TYPES) or ret_ in INT_TYPES and bt.endswith('*'): br[k] = '(%s)%s' % (ret_, paren_if_needed(b))
                return 'return %s ? %s : %s;' % (tern[0], br[0], br[1])
            if ' ? ' in e: return m.group(0)
            cm_ = CAST.match(e)
            if cm_:
                if _norm(cm_.group(0).strip('() ')) not in GENERIC_PTRS or not ret_.endswith('*'): return m.group(0)
                inner = strip_casts(e).strip(); it = expr_type(inner, f, lt)
                if it is not None and _norm(it) == _norm(ret_): return 'return %s;' % inner
                return 'return (%s)%s;' % (ret_, paren_if_needed(inner))
            t = expr_type(e, f, lt)
            if t is None: return m.group(0)
            n1 = re.sub(r'\bconst\b|\s', '', ret_); n2 = re.sub(r'\bconst\b|\s', '', t)
            if n1 == n2: return m.group(0)
            if n1 == n2 + '*' and n2 in CLASSES: return 'return &%s;' % e
            c1, c2 = n1.rstrip('*'), n2.rstrip('*')
            if ret_.endswith('*') and (t.endswith('*') or t in INT_TYPES):
                if c1 in CLASSES and c2 in CLASSES and n1.count('*') == n2.count('*') == 1 and is_sub(c2, c1): return m.group(0)
                return 'return (%s)%s;' % (ret_, paren_if_needed(e))
            if ret_ in INT_TYPES and t.endswith('*'): return 'return (%s)%s;' % (ret_, paren_if_needed(e))
            return m.group(0)
        code = re.sub(r'\breturn ([^;{}]+);', retcast, code)
        f._retcast = retcast
    else: f._retcast = None
    code = fix_compare_casts(code, f, lt)
    code = tr('fix_bare_names', fix_bare_names(code))
    code = drop_dead_assignments(code, f)
    code = tr('drop_write_only', drop_write_only(code, f))
    code = drop_unused_locals(code, f)
    def deref_addr(m):   # *(T **)(&x) -> x, or (T *)x when x is of another type
        t = re.sub(r'\s+', ' ', m.group(1)).strip(); pointee = re.sub(r' ?const$', '', t[:-1].strip()).strip()
        xt = expr_type(m.group(2), f, lt)
        if xt is None or _norm(xt) == _norm(pointee) or not pointee.endswith('*'): return m.group(2)
        return '(%s)%s' % (pointee, m.group(2))
    code = re.sub(r'\*\(((?:const )?[\w ]+?(?: ?\*+(?: ?const)?)+)\)\(&([\w\->.\[\]]+)\)', deref_addr, code)
    code = re.sub(r'^(\s+)((?:const )?[A-Za-z_]\w*) \*(\w+) = \((?:const )?(?:uint32|int32|uint8|uint16|float|void|int) \*\)(\(?&[^;]+);',
                  lambda m: m.group(0) if m.group(2).replace('const ', '') in ('uint32', 'int32', 'uint8', 'uint16', 'float', 'void') else '%s%s *%s = (%s *)%s;' % (m.group(1), m.group(2), m.group(3), m.group(2), m.group(4)), code, flags=re.M)
    def counted_store(m):   # ((T **)(member))[i] = x: the element's cast
        name, idx, rhs = m.group(1), m.group(2), m.group(3).strip()
        fi = field_by_name(f.cls, name) if f.cls else None
        if fi is None or fi.count <= 1: return m.group(0)
        ft = (field_type(fi) or '')
        if not ft.endswith('*') or rhs in ('NULL', '0') or CAST.match(rhs) or whole_cast(rhs): return '%s[%s] = %s;' % (name, idx, rhs)
        rt_ = expr_type(rhs, f, lt)
        if rt_ is None or _norm(rt_) == _norm(ft): return '%s[%s] = %s;' % (name, idx, rhs)
        fc_, rc_ = _norm(ft).rstrip('*'), _norm(rt_).rstrip('*')
        if fc_ in CLASSES and rc_ in CLASSES and rt_.count('*') == 1:
            if is_sub(rc_, fc_): return '%s[%s] = %s;' % (name, idx, rhs)
            if is_sub(fc_, rc_): return '%s[%s] = static_cast<%s>(%s);' % (name, idx, ft, rhs)
        return '%s[%s] = (%s)%s;' % (name, idx, ft, paren_if_needed(rhs))
    code = re.sub(r'\(\((?:const )?\w+ \*\*\)\(&?(\w+)\)\)\[([^\]]+)\] = ([^;{}]+);', counted_store, code)
    def counted(m):   # ((T **)(member))[i] / ((T **)(&member))[i]: a counted pointer field
        name, idx = m.group(2), m.group(3)
        fi = field_by_name(f.cls, name) if f.cls else None
        if fi is None or fi.count <= 1: return m.group(0)
        ft = (field_type(fi) or '').replace('const ', '')
        ct = m.group(1).replace('const ', '').strip()
        return '%s[%s]' % (name, idx) if _norm(ft) == _norm(ct[:-1]) else '(%s)%s[%s]' % (ct[:-1].strip(), name, idx)
    code = re.sub(r'\(\(((?:const )?\w+ \*\*)\)\(&?(\w+)\)\)\[([^\]]+)\]', counted, code)
    def member_word(m):   # (member)[k]: the k-th word of a member struct, or of the struct a field points at
        name, k = m.group(1), int(m.group(2))
        fi = field_by_name(f.cls, name) if f.cls else None
        if fi is None or fi.count != 1: return m.group(0)
        if fi.member and fi.member in CLASSES: sc, sep = fi.member, '.'
        else:
            ft = field_type(fi) or ''
            sc, sep = ft.replace('const ', '').rstrip('* ').strip(), '->'
            if not ft.endswith('*') or ft.count('*') != 1 or sc not in CLASSES: return m.group(0)
        o, sub, inner = field_at(sc, k * 4)
        if sub is None or inner != 0 or sub.member: return m.group(0)
        return '%s%s%s' % (name, sep, sub.name)
    code = re.sub(r'(?<![\w>.])\((\w+)\)\[(\d+)\]', member_word, code)
    def word_clear(m):   # X[i] = 0 over an object: its words
        t = expr_type(m.group(1), f, lt)
        if t is None or not t.endswith('*') or t.count('*') != 1 or t.replace('const ', '').rstrip('* ').strip() not in CLASSES: return m.group(0)
        return '((uint32 *)%s)[%s] = 0;' % (m.group(1), m.group(2))
    code = re.sub(r'(?<![\w>.])([\w\->.]+)\[(\w+)\] = 0;', word_clear, code)
    code = re.sub(r'\(\*\(code \*\)(\w+)\)\(', lambda m: '(*%s)(' % m.group(1) if f.cls and field_by_name(f.cls, m.group(1)) is not None and '(*)' in field_type(field_by_name(f.cls, m.group(1))) else m.group(0), code)
    code = re.sub(r'\(\*\(void \(\*\*\)\([^()]*\)\)\(&(\w+)\)\)\(', r'(*\1)(', code)   # a call through the field's address
    def struct_index(m):   # a Matrix4 / Vec3 value indexed as words
        base, k = m.group(1), int(m.group(2))
        t = expr_type(base, f, lt)
        if t == 'Matrix4': return '%s.m[%d]' % (base, k) if k < 16 else ('%s.flags' % base if k == 16 else m.group(0))
        if t == 'Vec3' and k < 3: return '%s.%s' % (base, 'xyz'[k])
        pt = (t or '').replace('const ', '').strip()
        lm = re.match(r'^(?:(.*)(->|\.))?(\w+)$', base)
        if lm:
            oc = f.cls if lm.group(1) is None else (expr_type(lm.group(1), f, lt) or '').replace('const ', '').rstrip('* ').strip()
            fl_ = field_by_name(oc, lm.group(3)) if oc in CLASSES else None
            if fl_ is not None and fl_.count > 1 and (lm.group(1) is not None or lm.group(3) not in lt): return m.group(0)
            if lm.group(1) is None and lm.group(3) in lt and re.search(r'^\s+[\w: ]+\**\s*%s\[' % re.escape(lm.group(3)), code, re.M): return m.group(0)
        if pt == 'Matrix4 *': return '%s->m[%d]' % (base, k) if k < 16 else ('%s->flags' % base if k == 16 else m.group(0))
        if pt == 'Vec3 *' and k < 3: return '%s->%s' % (base, 'xyz'[k])
        return m.group(0)
    code = re.sub(r'(?<![\w>.])([\w\->.]+)\[(\d+)\](?!\s*\[)', struct_index, code)
    def new_sub(m):   # the listing built a derived object with its base's constructor and its own table
        v, c = m.group(1), m.group(2)
        vc = class_of(f, v) or (expr_type(v, f, lt) or '').replace('const ', '').rstrip('* ').strip()
        if vc and vc in CLASSES and vc != c and c in CLASSES and is_sub(vc, c) and CLASSES[vc].ctor is None: return '%s = new %s;' % (v, vc)
        return m.group(0)
    code = re.sub(r'(?<![\w>.])([\w\->.]+) = new (\w+);', new_sub, code)
    code = re.sub(r'\(float\)\(float\)', '(float)', code)
    code = re.sub(r'\(\((\((?:const )?[\w: ]+?\*+\)[\w\->.\[\]]+)\)\)', r'(\1)', code)
    code = re.sub(r'\(double\)\(double\)', '(double)', code)
    code = re.sub(r'\(int32\)\(int32\)', '(int32)', code)
    code = re.sub(r'getType\(\) (==|!=) (0x[0-9a-f]+|\d+)\b', lambda m: 'getType() %s %s' % (m.group(1), TYPENAMES.get(int(m.group(2), 0), m.group(2))), code)
    for kv in set(re.findall(r'\b(\w+) = [\w\->.()]+->getType\(\);', code)):
        code = re.sub(r'\b%s (==|!=) (0x[0-9a-f]+|\d+)\b' % re.escape(kv), lambda m: '%s %s %s' % (kv, m.group(1), TYPENAMES.get(int(m.group(2), 0), m.group(2))), code)
        code = re.sub(r'\bcase (0x[0-9a-f]+|\d+):', lambda m: 'case %s:' % TYPENAMES.get(int(m.group(1), 0), m.group(1)), code) if re.search(r'switch \(%s\)' % re.escape(kv), code) else code
    code = re.sub(r'\*\(((?:const )?[\w ]+?\*)\s*(?:const )?\*\)\(&([\w\->.\[\]]+) \+ (\w+) \* 4\)', lambda m: '(&%s)[%s]' % (m.group(2), m.group(3)), code)   # the pointer fields after it
    code = re.sub(r'\*\(((?:const )?[\w ]+?\*)\s*(?:const )?\*\)\(&([\w\->.\[\]]+)\)', lambda m: '(%s)%s' % (m.group(1).strip(), m.group(2)), code)
    def intcast(m):   # x = (uint32)y with x a pointer: the pointer's cast, or none
        lt_ = expr_type(m.group(1), f, lt)
        if lt_ is None or not lt_.endswith('*') or '(*)' in lt_: return m.group(0)
        rt_ = expr_type(m.group(2), f, lt)
        if rt_ is not None and _norm(rt_) == _norm(lt_): return '%s = %s;' % (m.group(1), m.group(2))
        lc_, rc_ = _norm(lt_).rstrip('*'), _norm(rt_ or '').rstrip('*')
        if rt_ and lc_ in CLASSES and rc_ in CLASSES and lt_.count('*') == rt_.count('*') == 1 and is_sub(rc_, lc_): return '%s = %s;' % (m.group(1), m.group(2))
        return '%s = (%s)%s;' % (m.group(1), lt_, m.group(2))
    code = re.sub(r'(?<![\w>.)\]])([\w\->.\[\]]+) = \((?:uint32|int32)\)([\w\->.\[\]]+);', intcast, code)
    def valcast(m):   # (T *)x->f with f a T: &x->f
        t = expr_type(m.group(2), f, lt)
        return '&' + m.group(2) if t is not None and t.replace('const ', '').strip() == m.group(1) else m.group(0)
    code = re.sub(r'\((\w+) \*\)((?:\(\(\w+ \*\)\([^()]*\)\)|[\w\->.]+)->\w+)\b(?![\[(])', valcast, code)
    def matrix_cell(m):   # *(float *)(&M + c * 16 + r * 4) of a Matrix4 member: its cell
        return '%s.m[%s * 4 + %s]' % (m.group(1), m.group(2), m.group(3)) if expr_type(m.group(1), f, lt) == 'Matrix4' else m.group(0)
    code = re.sub(r'\*\((?:uint32|int32|float) \*\)\(&([\w\->.]+) \+ (\w+) \* 16 \+ (\w+) \* 4\)', matrix_cell, code)
    def addrcast(m):
        t = expr_type(m.group(2), f, lt)
        if t is not None and re.sub(r'\bconst\b|\s', '', t) == re.sub(r'\bconst\b|\s', '', m.group(1).strip('()')): return m.group(2)
        return m.group(1) + m.group(2)
    code = re.sub(r'(\((?:const )?(?:uint32|int32|uint8|uint16|int16) \*\))\((&[\w\->.\[\]]+)\)', addrcast, code)
    code = re.sub(r'(?<![\w)])(?<!new )\((&[\w\->.\[\]]+)\)(?![\[(]|->|\.)', r'\1', code)
    if f._retcast: code = re.sub(r'\breturn ([^;{}]+);', f._retcast, code)   # the late rules' casts
    code = unmask(code, parts)
    code = tr('rewrite_types', rewrite_types(code, f, lt))
    # the self parameter: `this`
    for sn in self_names(f):
        code = re.sub(r'(?<![\w>.])%s\b(?!\s*->)' % sn, 'this', code)
        code = re.sub(r'(?<![\w>.])%s->' % sn, 'this->', code)
    code = re.sub(r'\b(\w+)::this->', r'\1::', code)   # a base class's method on this
    if f.cls and has_iface(f.cls): code = re.sub(r'\(RootInterface \*\)\((?:\(uint8 \*\))?this \+ 4\)', 'static_cast<RootInterface *>(this)', code)
    code = re.sub(r'(?<![\w>.])(?<!\*\))this ([-+]) (?=[\w(])', r'(uint8 *)this \1 ', code)   # an unresolved offset: byte arithmetic, as the listing meant it
    for a_ in vtable_aliases(CODE[f.name]):   # a vtable word kept alive in a comma expression: gone
        code = re.sub(r'\((%s) = (?:\*\(int32 \*\)\(?[\w\->.]+(?: \+ 4)?\)?|[\w\->.]+->refCount), ' % re.escape(a_), '(', code)
    decl_types = dict((m.group(2), m.group(1)) for m in re.finditer(r'^\s+((?:const )?[A-Z]\w*) \*(\w+)(?: =|;|\[)', code, re.M))
    members = {}   # the object's own pointer fields named bare (`intersected + 4`): stepped like a typed local
    if f.cls and f.cls in CLASSES:
        for a_ in [f.cls] + ancestors(f.cls):
            for fi_ in LAYOUT.get(a_, {}).values():
                if fi_.count == 1 and not fi_.member and fi_.name not in lt and fi_.name not in [n for t, n in f.params]:
                    members[fi_.name] = field_type(fi_)
    def iface_part(m):   # `(RootInterface *)(x + 4)` with x typed to a class with the interface part: the C++ conversion
        inner = m.group(1).strip()
        t_ = expr_type(inner, f, lt)
        c_ = _norm(t_).rstrip('*') if t_ and t_.count('*') == 1 else None
        if c_ in CLASSES and has_iface(c_):
            return 'static_cast<%sRootInterface *>(%s)' % ('const ' if t_.startswith('const ') else '', inner)
        return m.group(0)
    code = re.sub(r'\((?:const )?RootInterface \*\)\((\*?[\w\->.\[\]]+) \+ 4\)', iface_part, code)
    code = re.sub(r'\((?:const )?RootInterface \*\)\((\*?[\w\->.\[\]]+) != NULL \? \1 \+ 4 : NULL\)', iface_part, code)
    for v in set(lt) | set(n for t, n in f.params) | set(members):   # the same on every object pointer: `node + 0x90` is a byte offset, not an index
        t_ = members[v] if v in members else getattr(f, 'retype', {}).get(v) or var_type(f, v)
        if v in decl_types: t_ = decl_types[v] + ' *'
        c_ = _norm(t_).rstrip('*') if t_ else None
        if not t_ or t_.count('*') != 1 or c_ not in CLASSES or v in self_names(f): continue
        if CLASSES[c_].table or has_iface(c_):
            if has_iface(c_):
                code = re.sub(r'\(?\*\(int32 \*\)\(%s \+ 4 \+ 4\)\)?' % re.escape(v), r'%s->refCount' % v, code)
                code = re.sub(r'\*\(int32 \*\)\(%s \+ 4\)' % re.escape(v), r'%s->refCount' % v, code)
            code = re.sub(r'(?<![\w>.*])(?<!\(uint8 \*\))%s ([-+]) (0x[0-9a-f]+|\d+)\b' % re.escape(v), r'(uint8 *)%s \1 \2' % v, code)
        elif CLASSES[c_].size and CLASSES[c_].size > 4:   # a plain struct pointer: steps in elements
            sz = CLASSES[c_].size
            def estep(m, sz=sz, v=v):
                n_ = int(m.group(2), 0)
                return '%s %s %d' % (v, m.group(1), n_ // sz) if n_ % sz == 0 else m.group(0)
            code = re.sub(r'(?<![\w>.*])%s ([-+]) (0x[0-9a-f]+|\d+)\b(?! \*)' % re.escape(v), estep, code)
    code = re.sub(r'(?<![\w>.])this\[', '((uint32 *)this)[', code)   # a word loop over the object itself
    def byte_steps(m):   # `(uint8 *&)field += n` from the field rewriting: the pointer stepped in bytes, its own type kept
        x, op, e = m.group(1), m.group(2), m.group(3)
        t_ = expr_type(x, f, lt)
        if t_ is None or not t_.endswith('*'): return m.group(0)
        return '%s = (%s)((uint8 *)%s %s %s);' % (x, t_, x, op, e)
    code = re.sub(r'\(uint8 \*&\)([\w\->.\[\]]+) ([-+])= ([^;]+);', byte_steps, code)
    if f.cls and f.cls in CLASSES:   # a member array stepped in bytes: `arr + i * size` is arr[i]
        for a_ in [f.cls] + ancestors(f.cls):
            for fi_ in LAYOUT.get(a_, {}).values():
                if fi_.count <= 1 or fi_.member: continue
                es_ = elem_size(fi_.ctype)
                if not es_ or es_ == 1: continue
                nm_ = re.escape(fi_.name)
                code = re.sub(r'\*\((?:const )?\w+ \*\*?\)\((?<![\w>.])%s \+ (\(?[^()]*?\)?) \* %d\)' % (nm_, es_), lambda m: '%s[%s]' % (fi_.name, strip_parens(m.group(1))), code)
                code = re.sub(r'(?<![\w>.])%s \+ (\(?[^()]*?\)?) \* %d\b' % (nm_, es_), lambda m: '%s + %s' % (fi_.name, strip_parens(m.group(1))), code)
                if fi_.ctype.endswith('*'): code = re.sub(r'\((?:const )?\w+ \*\)\((%s\[[^\]]+\])\)' % nm_, r'\1', code)
    fi0 = field_at(f.cls, 0)[1] if f.cls and f.cls in CLASSES else None
    if fi0 is not None and fi0.count > 1 and not fi0.member: code = re.sub(r'\(\((?:uint32|int32|uint8) \*\)this\)\[', fi0.name + '[', code)   # the array the object starts with
    code = tr('fix_float_mix', fix_float_mix(code, f, lt))
    code = float_bits_return(code, f, lt)
    for kw in CPP_KEYWORDS & (set(lt) | set(n for t, n in f.params)):
        if kw != 'this': code = re.sub(r'(?<![\w>.])%s\b' % kw, kw + '_', code)
    code = re.sub(r'\n\n\n+', '\n\n', code)
    code = re.sub(r'\n[ \t]*\n(\s*})', r'\n\1', code)
    code = re.sub(r'(\{[ \t]*\n)[ \t]*\n(?=\s*\S)', lambda m: m.group(1) if not re.match(r'\s*\S+ \*?\w+;', code[m.end():m.end()+60]) else m.group(0), code)
    return code
TYPENAMES = {}
for m in re.finditer(r'\b(SWVT_\w+)\s*=\s*(0x[0-9a-fA-F]+|\d+)', types_h): TYPENAMES[int(m.group(2), 0)] = m.group(1)   # several per line
ERRNAMES = {}
for m in re.finditer(r'\b(SWVE_\w+)\s*=\s*(-?\d+)', types_h): ERRNAMES[int(m.group(2))] = m.group(1)
FLOAT_DEFS = {}
FLOAT_HEX = {}
for m in re.finditer(r'#define (FLOAT_\w+) (0x[0-9A-Fa-f]{8})', mod_h): FLOAT_DEFS[m.group(1)] = float_lit(int(m.group(2), 16)); FLOAT_HEX[m.group(1)] = m.group(2).lower()
for fn_, fv_ in list(FLOAT_DEFS.items()):
    if fv_ in ('FLOAT_NAN', 'FLOAT_INFINITY', '-FLOAT_INFINITY'): FLOAT_DEFS[fn_] = '0x%08x' % int(re.search(r'#define %s (0x[0-9A-Fa-f]{8})' % fn_, mod_h).group(1), 16)

# ---------------------------------------------------------------- the sources
def banner_and_comment(f):
    return f.banner + (f.comment + '\n' if f.comment.strip() else '')
FILE_OF = {}
def file_of(f):
    if f.kind == 'math': return 'math'
    if f.kind == 'glue': return 'brew_glue'
    if f.kind == 'free':
        if re.match(r'swv_(Matrix4|Vec3|Vec4|Quaternion|Fixed|Colour|Abs|InvSqrt|IsPowerOfTwo|CountLeadingZeros|Reciprocal|SafeDivide|RoundToInt32|CheckFloat|GrowCapacity)', f.name) or f.name.startswith(('swvQuaternion', 'swvFixed', 'swvColour')): return 'swv_math'
        if re.match(r'swv_(Raster|Span|SetupFlat|FillRect|Rect|RayTriangle)', f.name): return 'raster'
        return 'swv_free'
    c = f.cls
    while c and CLASSES[c].base and CLASSES[c].base not in ('RootObject', 'Object3D', 'Node', 'Transformable', 'Array', 'Image2D', 'Mesh', 'Group', 'IndexBuffer', 'Section', 'M3GParser', 'RayIntersectionBase'): c = CLASSES[c].base
    if c and (CLASSES[c].base == 'Array' or c == 'Array'): return 'arrays'
    if c in ('RootObject', 'RootInterface'): return 'root'
    return camel_file(c) if c else 'swv_free'
def camel_file(n):
    return re.sub(r'(?<!^)(?=[A-Z])', '_', n).lower().replace('3_d', '3d').replace('2_d', '2d').replace('m3_g', 'm3g')
def emit_source(fn, funcs):
    out = ['/* %s.cpp - %s */\n#include "swv21brew.hpp"\n\nnamespace swv {\n\n' % (fn, ', '.join(sorted(set(f.cls for f in funcs if f.cls)) or ['free functions']))]
    for f in funcs:
        out.append(banner_and_comment(f))
        sig = signature(f)
        if f.kind == 'free': sig = re.sub(r'\bswv::', '', sig, 1)   # defined inside namespace swv
        if f.kind == 'glue' and f.name == 'AEEMod_Load': sig = 'extern "C" ' + sig
        body = convert_body(f)
        if getattr(f, 'param_aliases', None):   # an override's own parameter types (sig_params)
            for a in f.param_aliases:
                am = re.match(r'.*?(\w+) = \(.*\)(\w+);$', a)
                if am and f.method: body = re.sub(r'(\b\w+::%s\([^;]*?)\b%s\b' % (re.escape(f.method), am.group(1)), r'\g<1>' + am.group(2), body)
            body = body.replace('{\n', '{\n' + ''.join('  %s\n' % a for a in f.param_aliases), 1)
        if f.kind == 'ctor': sig += f.ctor_init + ('   /* %s bytes */' % f.alloc_size if getattr(f, 'alloc_size', None) else '')
        out.append(sig + '\n' + body + ('\n#endif' if '#ifndef KHVC_ASM_RUNTIME' in banner_and_comment(f) else '') + '\n\n')
    out.append('}   /* namespace swv */\n')
    return ''.join(out)

if __name__ == '__main__' and '--emit' in sys.argv:
    os.makedirs(OUT, exist_ok=True)
    for old in os.listdir(OUT):
        if old.endswith(('.cpp', '.hpp', '.json', '.md')): os.remove(os.path.join(OUT, old))
    files = collections.OrderedDict()
    for f in FUNCS.values():
        if f.kind == 'drop': continue
        files.setdefault(file_of(f), []).append(f)
    for fn, fs in files.items(): wr(os.path.join(OUT, fn + '.cpp'), emit_source(fn, fs))
    wr(os.path.join(OUT, 'swv21brew.hpp'), emit_header())
    wr(os.path.join(OUT, 'swv_types.hpp'), emit_types())
    wr(os.path.join(OUT, 'swv_data.hpp'), emit_data())
    wr(os.path.join(OUT, 'layout_check.cpp'), emit_layout_check())
    wr(os.path.join(OUT, 'names.json'), emit_names_json())
    wr(os.path.join(OUT, 'NAMES.md'), emit_names())
    for w in WARN: print('WARN', w)
    print('files:', len(files), 'unresolved raw accesses:', len(UNRESOLVED), 'in', len(set(u[0] for u in UNRESOLVED)), 'functions')
    if '--unresolved' in sys.argv:
        for k, v in sorted(collections.Counter(UNRESOLVED).items(), key=lambda x: (-x[1], x[0])): print('   ', v, k)
    cnt = collections.Counter((u[1], u[2]) for u in UNRESOLVED)
    for k, n in cnt.most_common(25): print('   ', k, n)
    sys.exit(0)
if __name__ == '__main__' and '--show' in sys.argv:
    for n in sys.argv[sys.argv.index('--show') + 1].split(','):
        f = FUNCS[n]
        print('==', n, f.kind, f.cls, f.params)
        print(signature(f)); print(convert_body(f))
    for w in WARN: print('WARN', w)
    sys.exit(0)
