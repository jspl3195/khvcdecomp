#!/usr/bin/env python3
"""cpp_convert.py: generates the C++98 tree cpp/kh_mod from the C listing kh_mod.c / kh_mod.h / kh_types.h.

The C listing is ADS C++ output read back as C: classes appear as structs with a `type_method(self, ...)`
function family, constructors as `type_create(self or 0, ...)`, destructors as `type_destroy(self, freeIt)`,
virtual calls as `(*self->vtable->slot)(self, ...)`, and the compiler's run-time routines (soft float, the
division helpers, memcpy, operator new / delete) as ordinary functions. This script turns them back:
classes with members and virtuals, constructors / destructors, native float / double arithmetic, `new` /
`delete`, BREW and Swerve interfaces as abstract classes.

Run from anywhere: `python tools/cpp_convert.py` (KH=<repository root> overrides the default, the script's parent
directory). It rewrites cpp/kh_mod/*, cpp/rt/* and cpp/brew/*; hand edits belong in the PATCHES table below, not in
the output. The remaining WARN lines it prints are known (listed in cpp/README.md).
"""
import os, re, sys, struct, collections

KH = os.environ.get('KH', os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # the repository root
OUT = os.path.join(KH, 'cpp')

def rd(p): return open(os.path.join(KH, p), encoding='utf-8').read()
def wr(p, s):
    p = os.path.join(OUT, p); os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w', encoding='utf-8', newline='\n').write(s)

WARN = []
def warn(*a):
    WARN.append(' '.join(str(x) for x in a))

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cpplib import (match_paren, split_args, segments, map_code, strip_parens, CAST, strip_casts, camel, float_lit, double_lit,
                    Field, FIELD_RE, parse_structs as _parse_structs, SIZES, sizeof as _sizeof, parse_params)

# ---------------------------------------------------------------- parse the headers
types_h = rd('kh_types.h'); mod_h = rd('kh_mod.h'); mod_c = rd('kh_mod.c'); brew_h = rd('brew_types.h'); swv_h = rd('swv_types.h'); common_h = rd('common.h')

STRUCTS = collections.OrderedDict()   # name -> {'fields': [Field], 'size': int or None, 'comment': trailing comment}
def parse_structs(h): _parse_structs(h, STRUCTS, warn)
def sizeof(f): return _sizeof(f, STRUCTS, warn)
parse_structs(types_h)
for _st in list(STRUCTS.values()):
    _pos = 0
    for _f in _st['fields']:
        if _f.offset is None: _f.offset = _pos
        _pos = _f.offset + sizeof(_f)
    if _st['size'] is None: _st['size'] = _pos

# prototypes of kh_mod.h: name -> dict(ret, params[(type, name)], addr, comment)
PROTO = collections.OrderedDict()
for m in re.finditer(r'^([A-Za-z_][\w \*]*?)\s*\b(\w+)\s*\(([^;{]*?)\)\s*;\s*/\*\s*(0x[0-9A-F]{8})(.*?)\*/', mod_h, re.M | re.S):
    PROTO[m.group(2)] = dict(ret=m.group(1).strip(), params=parse_params(m.group(3)), addr=int(m.group(4), 16), comment=m.group(5).strip())

# vtables of kh_mod.h
VTABLES = collections.OrderedDict()
for m in re.finditer(r'static code \*const (VTABLE_[0-9A-F]+)\[(\d+)\] = \{(.*?)\};', mod_h, re.S):
    VTABLES[m.group(1)] = re.findall(r'\(code \*\)(\w+)', m.group(3))

# ---------------------------------------------------------------- parse kh_mod.c
class Func:
    def __init__(self, addr, banner, comment, ret, name, params, body):
        self.addr = addr; self.banner = banner; self.comment = comment; self.ret = ret; self.name = name
        self.params = params; self.body = body
        self.cls = None; self.kind = 'free'   # free | method | static | ctor | dtor | virtual | glue | drop
        self.method = None; self.self_index = 0; self.aliases = set()
FUNCS = collections.OrderedDict()
units = re.split(r'(?=^/\* ==== 0x[0-9A-F]{8}  \(file offset 0x[0-9A-F]+\)  )', mod_c, flags=re.M)
for u in units[1:]:
    bm = re.match(r'(/\* ==== (0x[0-9A-F]{8})  \(file offset 0x[0-9A-F]+\)  (\S+)[^\n]*\n)', u)
    banner, addr = bm.group(1), int(bm.group(2), 16)
    rest = u[bm.end():]
    sm = re.search(r'^([A-Za-z_][\w \*]*?)\s*\b(\w+)\s*\(([^{;]*?)\)\s*\n\n?\{', rest, re.M | re.S)
    if not sm: warn('no function in unit', banner.strip()); continue
    comment = rest[:sm.start()].rstrip('\n')
    bstart = sm.end() - 1
    bend = rest.index('\n}\n', bstart) + 2
    body = rest[bstart:bend]
    f = Func(addr, banner, comment, sm.group(1).strip(), sm.group(2), parse_params(sm.group(3)), body)
    FUNCS[f.name] = f
    if f.name not in PROTO: PROTO[f.name] = dict(ret=f.ret, params=f.params, addr=addr, comment='')

# ---------------------------------------------------------------- the classes
# (class, struct, base, prefix, vtable, size)
CLASS_DEFS = [
    ('UIElement', 'UIElement', None, 'ui_element', 'VTABLE_00101724', 0x30),
    ('MenuItem', 'UIElement', 'UIElement', 'menu_item', 'VTABLE_001016E0', 0x70),
    ('TextLine', 'TextLine', 'UIElement', 'text_line', 'VTABLE_001016C0', 0x4c),
    ('TextBox', 'TextBox', 'UIElement', 'text_box', 'VTABLE_001016A0', 0x50),
    ('Screen', 'Screen', 'UIElement', 'screen', 'VTABLE_00101700', 0x48),
    ('Hud', 'Hud', 'Screen', 'hud', 'VTABLE_0010165C', 0xe4),
    ('Hitsphere', 'Hitsphere', None, 'hitsphere', 'VTABLE_00101650', 0xd4),
    ('Enemy', 'Enemy', None, 'enemy', 'VTABLE_00101680', 0x280),
    ('LevelObject', 'LevelObject', None, 'level_object', None, 0x110),
    ('MotionEntity', 'MotionEntity', 'LevelObject', 'motion_entity', None, 0x1c8),
    ('Camera', 'Camera', 'MotionEntity', 'camera', None, 0x214),
    ('Character', 'Character', 'MotionEntity', 'character', None, 0x338),
    ('CombatRegion', 'CombatRegion', 'LevelObject', 'combat_region', None, 0x158),
    ('BossCombatRegion', 'BossCombatRegion', 'LevelObject', 'boss_combat_region', None, 0x13c),
    ('Game', 'Game', None, 'game', None, 0x23c),
    ('ScreenStack', 'ScreenStack', None, 'screen_stack', None, 0x68),
    ('WebRequest', 'WebRequest', None, 'web_request', None, 0x5c),
    ('ScriptCommand', 'ScriptCommand', None, 'script_command', None, 0x50),
    ('ScriptSequence', 'ScriptSequence', None, 'script_sequence', None, 0x14),
    ('ItemDrops', 'ItemDrops', None, 'item_drops', None, 100),
    ('Progress', 'Progress', None, 'progress', None, 0x72c),
    ('Animations', 'Animations', None, 'animations', None, 0x71c),
    ('CollisionShape', 'CollisionShape', None, 'collision_shape', None, 0x48),
    ('TextStyle', 'TextStyle', None, 'text_style', None, 0x28),
    ('Intro', 'Intro', None, 'intro', None, 0xa4),
    ('TextTable', 'TextTable', None, 'text_table', None, 8),
    ('UIList', 'UIList', None, 'list', None, 0x14),
    ('SoundSet', 'SoundSet', None, 'sound_set', None, 0x34),
    ('SoundEntry', 'SoundEntry', None, 'sound_entry', None, 0xc),
    ('AppContext', 'AppContext', None, 'app_context', None, 0x14),
    ('KHApp', 'KHApp', None, 'app', None, 0xe0),
]
class Cls:
    def __init__(self, name, struct, base, prefix, vtable, size):
        self.name = name; self.struct = struct; self.base = base; self.prefix = prefix; self.vtable = vtable; self.size = size
        self.fields = []; self.methods = []   # Func list
        self.virtuals = collections.OrderedDict()   # method name -> Func (declared in this class)
CLASSES = collections.OrderedDict((c[0], Cls(*c)) for c in CLASS_DEFS)
STRUCT_CLASS = {}
for c in CLASSES.values():
    if c.struct not in STRUCT_CLASS or c.name == c.struct: STRUCT_CLASS[c.struct] = c.name
STRUCT_CLASS['UIElement'] = 'UIElement'
def base_size(c):
    return CLASSES[c.base].size if c.base else 0
def all_fields(cname):
    c = CLASSES[cname]
    return (all_fields(c.base) if c.base else []) + c.fields
def ancestors(cname):
    out = []; c = CLASSES[cname]
    while c.base: out.append(c.base); c = CLASSES[c.base]
    return out

# the fields of each class: the struct's fields from the base's size on (the subclasses were written out flat)
for c in CLASSES.values():
    st = STRUCTS[c.struct]; lo = base_size(c); hi = 0x30 if c.name == 'UIElement' else c.size
    for f in st['fields']:
        if f.offset is None: warn('no offset', c.struct, f.name); continue
        if lo <= f.offset < hi:
            if f.type in ('Screen',) or (f.name in ('element', 'entity') and f.type == 'uint8' and f.offset == 0): continue
            c.fields.append(f)
FIELD_ALIAS = {}   # (class, derived name) -> the base class's name of the same field
for c in CLASSES.values():
    if not c.base: continue
    for fl in STRUCTS[c.struct]['fields']:
        if fl.offset is None or fl.offset >= base_size(c): continue
        if fl.type.replace('struct ', '').strip() in STRUCTS or (fl.dims and fl.offset == 0): continue
        for a in ancestors(c.name):
            ac = CLASSES[a]
            if base_size(ac) <= fl.offset < ac.size:
                hit = [x for x in STRUCTS[ac.struct]['fields'] if x.offset == fl.offset]
                if hit and hit[0].name != fl.name and not hit[0].name.startswith('unknown_') and not fl.name.startswith('unknown_'):
                    FIELD_ALIAS[(c.name, fl.name)] = hit[0].name
                    warn('field alias', c.name, fl.name, '->', a, hit[0].name)
                elif hit and hit[0].name.startswith('unknown_') and not fl.name.startswith('unknown_'):
                    if not any(x.name == fl.name for x in ac.fields):
                        ac.fields.append(fl); ac.fields.sort(key=lambda x: x.offset)
                        warn('field promoted', c.name, fl.name, '->', a)
                break
# padding for gaps and the size check
for c in CLASSES.values():
    c.fields = [x for x in c.fields if not x.name.startswith('unknown_')]
    out = []; pos = base_size(c)
    for f in c.fields:
        if f.offset > pos: out.append(Field('uint8', 'unknown_%03x' % pos, ['0x%x' % (f.offset - pos)], '/* +0x%03x */' % pos))
        elif f.offset < pos: warn('overlap', c.name, f.name, hex(f.offset), hex(pos))
        out.append(f); pos = f.offset + sizeof(f)
    if pos < c.size: out.append(Field('uint8', 'unknown_%03x' % pos, ['0x%x' % (c.size - pos)], '/* +0x%03x */' % pos))
    elif pos > c.size: warn('too big', c.name, hex(pos), hex(c.size))
    c.fields = out
# the vtable pointer field goes away (the compiler's); the first word of a class with a vtable is its vptr
for c in CLASSES.values():
    c.fields = [f for f in c.fields if not (f.name == 'vtable' and f.offset == 0)]

# float fields: by their comments
for st in STRUCTS.values():
    for f in st['fields']:
        if f.type in ('uint32', 'uint32 *') and f.comment and re.search(r'\bfloats?\b(?!_)', f.comment, re.I):
            f.is_float = True

# ---------------------------------------------------------------- classify the functions
RUNTIME = set('''rt_div0 memset memcpy memcpy_word_aligned rt_sdiv rt_udiv set_errno rt_div0_raise float_raise_exception
raise_signal_and_exit raise_signal semihosting_exit default_signal_handler debug_write_char helper_malloc helper_malloc_2 helper_free
kh_GetErrnoPtr kh_GetFpStatusPtr double_to_float double_add double_reverse_subtract double_subtract double_reverse_divide double_divide
double_divide_mantissas double_compare_equal double_to_int int_to_double double_compare_greater double_compare_less double_multiply
double_remainder double_sqrt float_to_double float_add float_reverse_subtract float_subtract float_reverse_divide float_divide
float_compare_equal float_to_int int_to_float float_compare_greater float_compare_less float_multiply'''.split())
MATH = set('math_acos math_cos math_sin math_sqrt math_kernel_cos math_polynomial math_rem_pio2 math_kernel_sin float_cos float_sin float_sqrt'.split())
GLUE = set('''AEEMod_Load engine_memory_set_caching AEEApplet_New AEEApplet_Release AEEMod_CreateInstance AEEMod_Release AEEStaticMod_New
AEEApplet_AddRef AEEApplet_HandleEvent AEEMod_AddRef AEEMod_FreeResources AEEClsCreateInstance kh_HandleEvent kh_OnAppStop kh_OnAppStart
kh_OnKey kh_OnKeyRelease kh_show_error'''.split())
VTBL_SLOT_NAMES = {
    'UIElementVtbl': ['destroy', 'update', 'handleKey', 'drawOverChildren', 'draw', 'getPrimaryColor', 'getSecondaryColor', 'getBorderColor', 'resume'],
}
RENAME = {'ui_element_draw': 'render', 'screen_handle_key': 'dispatchKey', 'character_drop': 'dropItem', 'screen_stack_top': 'topScreen',
          'motion_entity_move_to': 'beginMoveTo', 'boss_combat_region_throw': 'throwHitsphere'}
CPP_KEYWORDS = set('new delete class this throw try catch template typename namespace operator using virtual explicit export friend inline mutable private protected public bool true false and or not xor asm'.split())
SELF_INDEX = {'enemy_get_player_point': 1, 'hitsphere_get_player_point': 1, 'node_get_world_position': 1, 'level_object_get_position': 1}
FORCE_CLASS = {'planar_distance_squared': 'Hitsphere', 'planar_distance_squared_2': 'Enemy', 'integer_to_wide': 'ScreenStack',
               'graphics_set_color': 'ScreenStack', 'display_set_color': 'ScreenStack', 'menu_add_buttons': 'ScreenStack',
               'key_picker_restore_original': 'MenuItem', 'key_picker_setup': 'MenuItem', 'ui_element_update_nothing': 'UIElement',
               'ui_element_handle_key_nothing': 'UIElement', 'ui_element_draw_over_children_nothing': 'UIElement',
               'ui_element_draw_nothing': 'UIElement', 'screen_handle_key_nothing': 'Screen', 'screen_resume_nothing': 'Screen'}
# functions whose address the code takes (callbacks, behaviour pointers): static members, their object stays a parameter
code_only = ''.join(t for c, t in segments(mod_c) if c)
ADDRESS_TAKEN = set(n for n in FUNCS if re.search(r'(?<![\w>.])' + n + r'\b(?!\s*\()', code_only))
ADDRESS_TAKEN -= set(['AEEMod_Load'])
ADDRESS_TAKEN |= set(['app_tick', 'kh_HandleEvent'])

MENU_FIELDS = set(f.name for f in CLASSES['MenuItem'].fields)
def find_class_by_prefix(name):
    best = None
    for c in CLASSES.values():
        if name.startswith(c.prefix + '_') and (best is None or len(c.prefix) > len(best.prefix)): best = c
    return best

for f in FUNCS.values():
    n = f.name
    if n.startswith('thunk_'): f.kind = 'drop'; continue
    if n in RUNTIME: f.kind = 'drop'; continue
    if n in MATH: f.kind = 'math'; continue
    if n in GLUE: f.kind = 'glue'; continue
    cls = None
    if n in FORCE_CLASS: cls = CLASSES[FORCE_CLASS[n]]
    else:
        si = SELF_INDEX.get(n, 0)
        if len(f.params) > si:
            t = f.params[si][0].replace('struct ', '').rstrip('* ').strip()
            if t in STRUCT_CLASS: cls = CLASSES[STRUCT_CLASS[t]]
            elif f.params[si][1] in ('context',) and t in ('int32', 'void', 'AppContext'): cls = CLASSES['AppContext']
        if cls is None:
            pc = find_class_by_prefix(n)
            if pc and (not f.params or f.params[0][0] in ('int32', 'void *')): cls = pc
    if cls is None: f.kind = 'free'; continue
    f.self_index = SELF_INDEX.get(n, 0)
    pc = find_class_by_prefix(n)
    if pc and pc is not cls and cls.name in ancestors(pc.name): cls = pc
    stem = n[len(cls.prefix) + 1:] if n.startswith(cls.prefix + '_') else n
    # ui_element_* functions that touch the menu items' fields are the menu item's
    if cls.name == 'UIElement' and f.params and f.params[0][1] not in ('element_unused',):
        p = f.params[0][1]
        used = set(re.findall(r'\b' + p + r'->(\w+)', f.body))
        if used & MENU_FIELDS: cls = CLASSES['MenuItem']
    f.cls = cls.name
    if n in RENAME: f.method = RENAME[n]
    elif stem.endswith('_nothing'):
        f.method = camel(stem[:-len('_nothing')])
    else: f.method = camel(stem)
    if stem == 'create': f.kind = 'ctor'
    elif stem == 'destroy': f.kind = 'dtor'
    elif n in ADDRESS_TAKEN: f.kind = 'static'
    else: f.kind = 'method'
    cls.methods.append(f)

# the virtual slots' canonical signatures: the Vtbl structs of kh_types.h
VTBL_OF = {'VTABLE_00101650': 'HitsphereVtbl', 'VTABLE_00101680': 'EnemyVtbl'}
for v in VTABLES:
    if v not in VTBL_OF: VTBL_OF[v] = 'UIElementVtbl'
SLOT_SIGS = {}   # vtbl struct -> [(ret, [(type, name)...] without self)]
for vt in set(VTBL_OF.values()):
    m = re.search(r'typedef struct %s \{(.*?)\n\} %s;' % (vt, vt), types_h, re.S)
    body = re.sub(r'/\*.*?\*/', '', m.group(1), flags=re.S)
    sigs = []
    for sm in re.finditer(r'([\w\s\*]+?)\(\*(\w+)\)\s*\((.*?)\)\s*;', body, re.S):
        ps = parse_params(re.sub(r'\s+', ' ', sm.group(3)))
        sigs.append((sm.group(1).strip(), sm.group(2), ps[1:]))
    SLOT_SIGS[vt] = sigs
# the virtual slots: the class owning each vtable declares the slot virtual when the slot's function is its own
for c in CLASSES.values():
    if not c.vtable: continue
    names = [sig[1] for sig in SLOT_SIGS[VTBL_OF[c.vtable]]]
    for k, fn in enumerate(VTABLES[c.vtable]):
        f = FUNCS[fn]
        if f.kind != 'dtor': f.method = names[k]
        if f.cls == c.name:
            f.kind = 'virtual' if f.kind not in ('dtor',) else 'dtor'
            c.virtuals[f.method] = f
        elif f.cls not in ancestors(c.name) + [c.name]:
            warn('vtable', c.vtable, 'slot', k, fn, 'belongs to', f.cls)
for c in CLASSES.values():
    if c.vtable or c.base in ('UIElement', 'MenuItem', 'TextLine', 'TextBox', 'Screen', 'Hud'):
        for f in c.methods:
            if f.kind == 'dtor': f.kind = 'vdtor'

for c in CLASSES.values():
    if not c.vtable: continue
    for k, fn in enumerate(VTABLES[c.vtable]):
        f = FUNCS[fn]
        if f.kind in ('dtor', 'vdtor'): continue
        ret, slot, cparams = SLOT_SIGS[VTBL_OF[c.vtable]][k]
        own = f.params[:f.self_index] + f.params[f.self_index + 1:]
        vparams = []
        for i, (ct, cn) in enumerate(cparams):
            if i < len(own):
                ot, on = own[i]
                vparams.append((ot if (ot.endswith('*') or ct == ot) else ct, on))
            else: vparams.append((ct, cn))
        if len(own) > len(cparams): warn('virtual with more parameters than its slot', fn)
        f.vparams = vparams; f.vret = ret if f.ret in ('int32', 'uint32', 'void') and ret != f.ret and False else f.ret

for c in CLASSES.values():
    names = set(x.name for x in all_fields(c.name))
    for f in c.methods:
        if f.method in CPP_KEYWORDS: warn('method named with a C++ keyword', f.name, f.method)
        if f.method in names: warn('method clashes with a field', f.name, f.method)

# C name -> C++ qualified name
def cpp_name(f):
    if f.kind in ('method', 'virtual', 'static'): return '%s::%s' % (f.cls, f.method)
    if f.kind == 'ctor': return '%s::%s' % (f.cls, f.cls)
    if f.kind in ('dtor', 'vdtor'): return '%s::~%s' % (f.cls, f.cls)
    if f.kind == 'math': return 'Math::' + {'math_acos': 'acos', 'math_cos': 'cos', 'math_sin': 'sin', 'math_sqrt': 'sqrt', 'math_kernel_cos': 'kernelCos',
                                          'math_polynomial': 'polynomial', 'math_rem_pio2': 'remPio2', 'math_kernel_sin': 'kernelSin',
                                          'float_cos': 'cosf', 'float_sin': 'sinf', 'float_sqrt': 'sqrtf'}[f.name]
    if f.kind == 'glue': return f.name
    return camel(f.name) if f.kind == 'free' else f.name

# ---------------------------------------------------------------- float / double type inference
FLOAT_OPS = {'float_add': 2, 'float_subtract': 2, 'float_reverse_subtract': 2, 'float_multiply': 2, 'float_divide': 2, 'float_reverse_divide': 2,
             'float_compare_equal': 2, 'float_compare_greater': 2, 'float_compare_less': 2}
DOUBLE_OPS = {'double_add': 2, 'double_subtract': 2, 'double_reverse_subtract': 2, 'double_multiply': 2, 'double_divide': 2, 'double_reverse_divide': 2,
              'double_compare_equal': 2, 'double_compare_greater': 2, 'double_compare_less': 2, 'double_remainder': 2, 'double_sqrt': 1,
              'math_acos': 1, 'math_cos': 1, 'math_sin': 1, 'math_sqrt': 1}
FLOAT_RESULT = set(['float_add', 'float_subtract', 'float_reverse_subtract', 'float_multiply', 'float_divide', 'float_reverse_divide', 'int_to_float',
                    'double_to_float', 'float_sqrt', 'float_cos', 'float_sin'])
DOUBLE_RESULT = set(['double_add', 'double_subtract', 'double_reverse_subtract', 'double_multiply', 'double_divide', 'double_reverse_divide',
                     'double_remainder', 'double_sqrt', 'float_to_double', 'int_to_double', 'math_acos', 'math_cos', 'math_sin', 'math_sqrt'])
FLOAT_ARG = {'float_to_int': [0], 'float_to_double': [0], 'float_sqrt': [0], 'float_cos': [0], 'float_sin': [0]}
for k, v in FLOAT_OPS.items(): FLOAT_ARG[k] = list(range(v))
DOUBLE_ARG = {'double_to_int': [0], 'double_to_float': [0]}
for k, v in DOUBLE_OPS.items(): DOUBLE_ARG[k] = list(range(v))

# typed entities: ('field', struct, name) | ('var', func, name) | ('ret', func); value 'f' (float) or 'd' (double)
ENT = {}
for sname, st in STRUCTS.items():
    for f in st['fields']:
        if f.is_float: ENT[('field', sname, f.name)] = 'f'
        if f.type == 'float64': ENT[('field', sname, f.name)] = 'd'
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
for m in re.finditer(r'static const float64 (\w+) =', mod_h): CONST_ENT[m.group(1)] = 'd'
for m in re.finditer(r'#define (FLOAT_\w+) 0x', mod_h): CONST_ENT[m.group(1)] = 'f'
for m in re.finditer(r'static const uint32 (\w+)\[\d+\] = \{\s*/\*[^*]*floats?', mod_h): CONST_ENT[m.group(1)] = 'fa'
DATA_ARRAYS = set(m.group(1) for m in re.finditer(r'static const uint32 (\w+)\[\d+\] = \{', mod_h))   # the word tables: floats when read as such

def local_types(f):
    """declared type of each param / local of f: name -> type string"""
    d = {}
    for t, n in f.params: d[n] = t
    for line in f.body.split('\n'):
        m = re.match(r'^\s+((?:const )?(?:struct )?[A-Za-z_]\w*(?: \*+)?)(?:(?<=\*)\s*|\s+)([A-Za-z_]\w*(?:\[[^\]]*\])?(?:\s*,\s*\*?\s*[A-Za-z_]\w*(?:\[[^\]]*\])?)*)\s*(?:;|=[^=])', line)
        if m and m.group(1).split()[0] not in ('return', 'goto', 'else', 'break', 'continue'):
            for v in m.group(2).split(','):
                v = v.strip(); star = v.startswith('*'); v = v.lstrip('* ')
                d[re.sub(r'\[.*', '', v)] = m.group(1) + (' *' if star else '')
    return d

def expr_entity(e, f, ltypes):
    """the typed entity an lvalue expression names, or None"""
    e = strip_casts(e)
    e = re.sub(r'\s+', '', e)
    cm = re.match(r'^&?\(\((?:const)?(?:struct)?([A-Za-z_]\w*)\*\)[^()]*(?:\([^()]*\)[^()]*)*\)((?:->\w+|\.\w+|\[[^\]]*\])+)$', e)
    if cm:   # ((Type *)x)->field...: the chain starts at Type
        t, parts, ent = cm.group(1), re.findall(r'->\w+|\.\w+|\[[^\]]*\]', cm.group(2)), None
        for p_ in parts:
            if p_[0] == '[': continue
            st = STRUCTS.get(t)
            if st is None: return None
            fl = [x for x in st['fields'] if x.name == p_.lstrip('->.')]
            if not fl: return None
            ent = ('field', t, fl[0].name)
            t = fl[0].type.replace('struct ', '').replace('const ', '').rstrip('* ').strip()
        return ent
    m = re.match(r'^&?([A-Za-z_]\w*)((?:->\w+|\.\w+|\[[^\]]*\])*)$', e)
    if not m: return None
    base, chain = m.group(1), m.group(2)
    if base in CONST_ENT: return ('const', base)
    if base in DATA_ARRAYS and chain.startswith('['): return ('table', base)
    if not chain or chain.startswith('['): return ('var', f.name, base)
    # follow the chain through the struct types
    t = ltypes.get(base)
    if t is None: return None
    t = t.replace('struct ', '').replace('const ', '').rstrip('* ').strip()
    parts = re.findall(r'->\w+|\.\w+|\[[^\]]*\]', chain)
    ent = None
    for i, p in enumerate(parts):
        if p[0] == '[': continue
        fname = p.lstrip('->.')
        st = STRUCTS.get(t)
        if st is None: return None
        fl = [x for x in st['fields'] if x.name == fname]
        if not fl: return None
        ent = ('field', t, fname)
        t = fl[0].type.replace('struct ', '').replace('const ', '').rstrip('* ').strip()
    return ent

INT_TYPES = set(['int32', 'int16', 'int8', 'uint16', 'uint8', 'char', 'boolean', 'int', 'uint', 'AECHAR', 'AEECLSID', 'uint32 **', 'int32 *', 'int16 *', 'uint8 *', 'char *', 'const char *', 'AECHAR *'])
def seed_ints():
    for sname, st in STRUCTS.items():
        for fl in st['fields']:
            if fl.type in INT_TYPES and ('field', sname, fl.name) not in ENT: ENT[('field', sname, fl.name)] = 'i'
    for f in FUNCS.values():
        for t, n in f.params:
            if t in INT_TYPES and ('var', f.name, n) not in ENT: ENT[('var', f.name, n)] = 'i'
        if f.ret in INT_TYPES and ('ret', f.name) not in ENT: ENT[('ret', f.name)] = 'i'
        for n, t in local_types(f).items():
            if t in INT_TYPES and ('var', f.name, n) not in ENT: ENT[('var', f.name, n)] = 'i'
    for n in list(FLOAT_ARG) + list(DOUBLE_ARG) + ['float_to_int', 'double_to_int']:
        if n in PROTO:
            for t, pn in PROTO[n]['params']:
                if ('var', n, pn) not in ENT: ENT[('var', n, pn)] = 'i'
            if ('ret', n) not in ENT: ENT[('ret', n)] = 'i'
    for n in RUNTIME | GLUE:
        if n in PROTO:
            for t, pn in PROTO[n]['params']:
                if ('var', n, pn) not in ENT: ENT[('var', n, pn)] = 'i'
            if ('ret', n) not in ENT: ENT[('ret', n)] = 'i'
ENGINE_SLOTS = {}   # (vtbl struct, method) -> [(type, name)] without self
for m in re.finditer(r'typedef struct (Swerve\w+Vtbl) \{(.*?)\n\} \1;', types_h, re.S):
    body = re.sub(r'/\*.*?\*/', '', m.group(2), flags=re.S)
    for sm in re.finditer(r'([\w\s\*]+?)\(\*(\w+)\)\s*\((.*?)\)\s*;', body, re.S):
        ENGINE_SLOTS[(m.group(1), sm.group(2))] = parse_params(re.sub(r'\s+', ' ', sm.group(3)))[1:]
def engine_slot_params(vtbl, method):
    """the slot's parameters, looked up through the vtbl struct's bases"""
    while vtbl:
        if (vtbl, method) in ENGINE_SLOTS: return vtbl, ENGINE_SLOTS[(vtbl, method)]
        m = re.search(r'typedef struct %s \{\s*(Swerve\w+Vtbl) base;' % vtbl, types_h)
        vtbl = m.group(1) if m else None
    return None, None
def seed_engine_ints():
    for (vt, mname), ps in ENGINE_SLOTS.items():
        for i, (t, n) in enumerate(ps):
            if t not in ('uint32', 'uint32 *') and ('slot', vt, mname, i) not in ENT: ENT[('slot', vt, mname, i)] = 'i'
INT_AS_FLOAT = set()
def infer():
    seed_ints(); seed_engine_ints()
    changed = True; rounds = 0
    while changed and rounds < 8:
        changed = False; rounds += 1
        for f in FUNCS.values():
            if f.kind == 'drop': continue
            lt = local_types(f); code = ''.join(t for c, t in segments(f.body) if c)
            def typ(e):
                """'f' | 'd' | None for an expression"""
                try: e = strip_parens(e)
                except ValueError: return None
                if re.match(r'^\(\s*(?:u?int(?:8|16|32)?|uint|boolean|char|AECHAR|int16|uint16)\s*\)', e): return None
                m = re.match(r'^(\w+)\s*\(', e)
                try: whole = m and match_paren(e, m.end() - 1) == len(e) - 1
                except ValueError: return None
                if whole:
                    n = m.group(1)
                    k = ENT.get(('ret', n))
                    return None if k == 'i' else k
                if re.match(r'^0x[0-9a-fA-F]+$', e) or re.match(r'^\d+$', e): return None
                en = expr_entity(e, f, lt)
                if en and en[0] == 'const': return CONST_ENT[en[1]][0]
                k = ENT.get(en) if en else None
                return None if k == 'i' else k
            def word_typed(en):
                """whether the entity is a plain word (or word array / pointer) the kind can retype"""
                if en[0] == 'var':
                    t = lt.get(en[2])
                    if t is None: return True   # a declaration the scan missed: leave it to the old rule
                elif en[0] == 'field':
                    fl = [x for x in STRUCTS[en[1]]['fields'] if x.name == en[2]]
                    if not fl: return True
                    t = fl[0].type
                else: return True
                t = re.sub(r'\s+', ' ', t.replace('struct ', '').replace('const ', '')).strip()
                return t in ('uint32', 'uint32 *', 'uint32 **', 'undefined4', 'float64', 'float64 *')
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
            # calls: arguments <-> parameters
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
                            INT_AS_FLOAT.add(en_); warn('int-typed', en_, 'is a %s operand of %s in %s: fix its type in the C headers' % (pk, n, f.name))
                    if pk and not ak: mark(a, pk)
                    elif ak and not pk and n in FUNCS: ENT[('var', n, ps[i][1])] = ak; changed = True
            # engine calls: (*((const SwerveXVtbl *)o->pvt)->M)(o, args)
            for m in re.finditer(r'\(\*\(\(const (Swerve\w+Vtbl) \*\)[^()]+?->pvt\)->(\w+)\)\s*\(', code):
                try: close = match_paren(code, m.end() - 1)
                except ValueError: continue
                args = split_args(code[m.end():close])[1:]
                dv, dps = engine_slot_params(m.group(1), m.group(2))
                if dv is None: warn('engine slot not declared', m.group(1), m.group(2)); continue
                for i, a in enumerate(args):
                    key = ('slot', dv, m.group(2), i)
                    sk = ENT.get(key); ak = typ(a)
                    if sk == 'i': continue   # a void * / int slot says nothing about the argument
                    if sk and not ak: mark(a, sk)
                    elif ak and not sk and ENT.get(key) != 'i': ENT[key] = ak; changed = True
            # assignments and returns
            for m in re.finditer(r'(?<![=!<>])\s([^;{}\n]*?)\s=\s([^;]*?);', code):   # the left side stays on its line
                l, r = m.group(1), m.group(2)
                if re.match(r'^\s*(?:const )?(?:struct )?[A-Za-z_]\w*(?: \*+)?\s+\**[A-Za-z_]\w*', l):   # a declaration with initialiser
                    l = l.split()[-1].lstrip('*')
                lk, rk = typ(l), typ(r)
                if lk and not rk: mark(r, lk)
                elif rk and not lk: mark(l, rk)
            for m in re.finditer(r'\breturn\s+([^;]+);', code):
                rk = typ(m.group(1)); fk = ENT.get(('ret', f.name))
                if fk == 'i': continue
                if rk and not fk: ENT[('ret', f.name)] = rk; changed = True
                elif fk and not rk: mark(m.group(1), fk)
            # comparisons
            for m in re.finditer(r'([\w\->.\[\]]+)\s*(==|!=|<|>|<=|>=)\s*([\w\->.\[\]]+)', code):
                a, b = m.group(1), m.group(3)
                ak, bk = typ(a), typ(b)
                if ak and not bk: mark(b, ak)
                elif bk and not ak: mark(a, bk)
infer()
# apply to struct fields
for (kind, *rest), k in list(ENT.items()):
    if kind == 'field':
        st, name = rest
        for fl in STRUCTS[st]['fields']:
            if fl.name == name and fl.type in ('uint32', 'uint32 *') and k == 'f': fl.is_float = True
ENT = dict((k, v) for k, v in ENT.items() if v != 'i')
# the derived classes' fields were taken from their own structs; a base field marked through a subclass's struct
for c in CLASSES.values():
    for fl in c.fields:
        for anc in [c.struct] + [CLASSES[a].struct for a in ancestors(c.name)]:
            if ENT.get(('field', anc, fl.name)) == 'f' and fl.type in ('uint32', 'uint32 *'): fl.is_float = True

def cpp_type(t, kind=None):
    """C type -> C++ type; kind 'f' / 'd' retypes uint32 / float64"""
    t = t.replace('struct ', '')
    t = re.sub(r'\bfloat64\b', 'double', t)
    t = re.sub(r'\bundefined4\b', 'uint32', t)
    if kind == 'f': t = re.sub(r'\buint32\b', 'float', t)
    if kind == 'd': t = re.sub(r'\buint32\b', 'double', t)
    return t

def param_decls(f, skip_self=True):
    out = []
    params = f.params
    if f.kind == 'virtual' and getattr(f, 'vparams', None) is not None:
        params = [f.params[f.self_index]] + f.vparams
        if f.self_index != 0: warn('virtual with self not first', f.name)
    for i, (t, n) in enumerate(params):
        if skip_self and f.kind in ('method', 'virtual', 'ctor', 'dtor', 'vdtor') and i == f.self_index: continue
        if f.kind in ('dtor', 'vdtor') and i == 1: continue
        k = ENT.get(('var', f.name, n))
        tt = cpp_type(t, k)
        if '(*)' in tt: out.append(tt.replace('(*)', '(*%s)' % n))
        elif '[' in tt:
            b, dims = tt.split('[', 1); out.append('%s %s[%s' % (b.strip(), n, dims))
        else: out.append('%s%s%s' % (tt, '' if tt.endswith('*') else ' ', n))
    return ', '.join(out)

INT_RETURN = set(['screen_stack_scale'])   # a uint64 return that is rt_sdiv's quotient:remainder; the quotient is used
def ret_type(f):
    k = ENT.get(('ret', f.name))
    if f.name in INT_RETURN: return 'int32'
    return cpp_type(f.ret, k)

# ---------------------------------------------------------------- body rewriting
CMP = {'FLOAT_LT': '<', 'FLOAT_LE': '<=', 'FLOAT_GT': '>', 'FLOAT_GE': '>=', 'FLOAT_EQ': '==',
       'DOUBLE_LESS': '<', 'DOUBLE_LESS_EQUAL': '<=', 'DOUBLE_EQUAL': '=='}
FLOAT_BUILD = {'float_add': '({0} + {1})', 'float_subtract': '({0} - {1})', 'float_reverse_subtract': '({1} - {0})', 'float_multiply': '({0} * {1})',
               'float_divide': '({0} / {1})', 'float_reverse_divide': '({1} / {0})', 'int_to_float': '(float){0}', 'float_to_int': '(int32){0}',
               'float_to_double': '(double){0}', 'double_to_float': '(float){0}', 'double_add': '({0} + {1})', 'double_subtract': '({0} - {1})',
               'double_reverse_subtract': '({1} - {0})', 'double_multiply': '({0} * {1})', 'double_divide': '({0} / {1})', 'double_reverse_divide': '({1} / {0})',
               'int_to_double': '(double){0}', 'double_to_int': '(int32){0}', 'float_sqrt': 'Math::sqrtf({0})', 'float_cos': 'Math::cosf({0})',
               'float_sin': 'Math::sinf({0})', 'math_sqrt': 'Math::sqrt({0})', 'math_cos': 'Math::cos({0})', 'math_sin': 'Math::sin({0})',
               'math_acos': 'Math::acos({0})', 'double_sqrt': 'Math::ieeeSqrt({0})', 'double_remainder': 'Math::remainder({0}, {1})'}
MATH_NAMES = {'math_acos': 'acos', 'math_cos': 'cos', 'math_sin': 'sin', 'math_sqrt': 'sqrt', 'math_kernel_cos': 'kernelCos',
              'math_polynomial': 'polynomial', 'math_rem_pio2': 'remPio2', 'math_kernel_sin': 'kernelSin',
              'float_cos': 'cosf', 'float_sin': 'sinf', 'float_sqrt': 'sqrtf'}
DOUBLE_TABLES = ['ACOS_NUMERATOR_TABLE', 'ACOS_DENOMINATOR_TABLE', 'COS_KERNEL_TABLE', 'LARGE_ARGUMENT_SCALE_TABLE', 'HALF_PI_PIECES_TABLE',
                 'SIN_KERNEL_TABLE']
# the double constants: every X_LOW_WORD / X_HIGH_WORD pair of kh_mod.h
DOUBLE_CONSTS = collections.OrderedDict()
for m in re.finditer(r'#define (\w+)_LOW_WORD\s+(0x[0-9A-Fa-f]+)u?', mod_h):
    hm = re.search(r'#define %s_HIGH_WORD\s+(0x[0-9A-Fa-f]+)u?' % m.group(1), mod_h)
    if hm: DOUBLE_CONSTS[m.group(1)] = (int(m.group(2), 16), int(hm.group(1), 16))
CONST_ENT.update((k, 'd') for k in DOUBLE_CONSTS)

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
    if re.match(r'^\w+\(', e) and match_paren(e, e.index('(')) == len(e) - 1: return e
    return '(%s)' % e

def rewrite_compares(code):
    """float_compare_X(a, b), !?MACRO(c, d) -> (c op d)"""
    pos = 0
    while True:
        m = re.compile(r'(?<![\w>.])((?:float|double)_compare_\w+)\s*\(').search(code, pos)
        if not m: return code
        try: c1 = match_paren(code, m.end() - 1)
        except ValueError: pos = m.end(); continue
        m2 = re.compile(r'(?:\s|\x01\d+\x01)*,(?:\s|\x01\d+\x01)*(!?)\s*((?:FLOAT|DOUBLE)_\w+)\s*\(').match(code, c1 + 1)
        if not m2 or m2.group(2) not in CMP: warn('compare form', code[m.start():c1 + 40].replace('\n', ' ')); pos = m.end(); continue
        c2 = match_paren(code, m2.end() - 1)
        kind = 'f' if m2.group(2).startswith('FLOAT') else 'd'
        a, b = split_args(code[m2.end():c2])
        rep = '(%s %s %s)' % (paren_if_needed(lit_arg(a, kind)), CMP[m2.group(2)], paren_if_needed(lit_arg(b, kind)))
        if m2.group(1): rep = '!' + rep
        code = code[:m.start()] + rep + code[c2 + 1:]
        pos = m.start()

def rewrite_div(code):
    pos = 0
    while True:
        m = re.compile(r'(?<![\w>.])(rt_sdiv|rt_udiv)\s*\(').search(code, pos)
        if not m: return code
        close = match_paren(code, m.end() - 1)
        d, n = split_args(code[m.end():close])
        tail = re.compile(r'\s*\.\s*(low|high)').match(code, close + 1)
        d = paren_if_needed(d); n = paren_if_needed(n)
        if m.group(1) == 'rt_udiv': n = '(uint32)' + n
        if tail: rep = '(%s %s %s)' % (n, '/' if tail.group(1) == 'low' else '%', d); end = tail.end()
        else: rep = '(%s / %s)' % (n, d); end = close + 1
        code = code[:m.start()] + rep + code[end:]; pos = m.start()

def rewrite_interface_calls(code):
    """(*E->pvt->M)(E, args) and E->pvt->M(E, args) -> E->M(args); (*E->vtable->m)(E, args) -> E->m(args);
       (*((const SwerveXVtbl *)E->pvt)->M)(E, args) -> ((ISwerveX *)E)->M(args)"""
    pos = 0
    while True:
        m = re.compile(r'\(\*\(\(const Swerve(\w+)Vtbl \*\)').search(code, pos)
        if not m: break
        # the object: up to "->pvt)" at depth 0
        i = m.end(); depth = 0
        while i < len(code):
            if code[i] == '(': depth += 1
            elif code[i] == ')':
                if depth == 0: break
                depth -= 1
            i += 1
        objtext = code[m.end():i]
        if not objtext.endswith('->pvt'): warn('engine call form', code[m.start():i + 10]); pos = m.end(); continue
        m2 = re.compile(r'\)->(\w+)\)\s*\(').match(code, i)
        if not m2: warn('engine call form 2', code[m.start():i + 20]); pos = m.end(); continue
        close = match_paren(code, m2.end() - 1)
        args = split_args(code[m2.end():close])
        obj = objtext[:-5].strip()
        if not args or re.sub(r'\s+', '', strip_casts(args[0])) != re.sub(r'\s+', '', strip_casts(obj)):
            warn('engine call: first argument is not the object', obj, args[:1])
        rep = '((ISwerve%s *)%s)->%s(%s)' % (m.group(1), obj, m2.group(1), ', '.join(args[1:]))
        code = code[:m.start()] + rep + code[close + 1:]; pos = m.start()
    for kind in ('pvt', 'vtable'):
        pos = 0
        while True:
            m = re.compile(r'->%s->(\w+)\s*\)\s*\(' % kind).search(code, pos)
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
            close = match_paren(code, m.end() - 1)
            args = split_args(code[m.end():close])
            if not args or re.sub(r'\s+', '', strip_casts(args[0])) != re.sub(r'\s+', '', strip_casts(obj)):
                warn('interface call: first argument is not the object', obj, args[:1])
            rep = '%s->%s(%s)' % (paren_if_needed(obj), m.group(1), ', '.join(args[1:]))
            code = code[:i] + rep + code[close + 1:]; pos = i
        # the E->pvt->M(E, args) form (no (* ) group)
        pos = 0
        while True:
            m = re.compile(r'([\w\->.\[\]]+)->%s->(\w+)\s*\(' % kind).search(code, pos)
            if not m: break
            close = match_paren(code, m.end() - 1)
            args = split_args(code[m.end():close]); obj = m.group(1)
            if not args or re.sub(r'\s+', '', strip_casts(args[0])) != re.sub(r'\s+', '', obj):
                warn('interface call (plain form): first argument is not the object', obj, args[:1]); pos = m.end(); continue
            rep = '%s->%s(%s)' % (obj, m.group(2), ', '.join(args[1:]))
            code = code[:m.start()] + rep + code[close + 1:]; pos = m.start()
    code = re.sub(r'\(\*\(\*\(const UIElementVtbl \*\*\)([^;]*?)\)->(\w+)\)\(\1\)',
                  lambda m: '((UIElement *)%s)->%s()' % (strip_parens(m.group(1)), '~UIElement' if m.group(2) == 'destroy' else m.group(2)), code)
    return code

def self_names(f):
    return set([f.params[f.self_index][1]]) | f.aliases if f.params and f.kind in ('method', 'virtual', 'ctor', 'dtor', 'vdtor') else set()

CALL_NAMES = None
def rewrite_calls(code, f):
    """calls of the listing's functions -> the C++ forms"""
    global CALL_NAMES
    if CALL_NAMES is None:
        names = set(n for n in FUNCS if FUNCS[n].kind != 'drop') | set(FLOAT_BUILD) | set(n for n in FUNCS if n.startswith('thunk_'))
        names |= set(['helper_malloc', 'helper_malloc_2', 'helper_free', 'memcpy_word_aligned'])
        CALL_NAMES = re.compile(r'(?<![\w>.:])(' + '|'.join(sorted(names, key=len, reverse=True)) + r')\s*\(')
    selfs = self_names(f)
    pos = 0
    while True:
        m = CALL_NAMES.search(code, pos)
        if not m: return code
        n = m.group(1)
        try: close = match_paren(code, m.end() - 1)
        except ValueError: pos = m.end(); continue
        args = [rewrite_calls(a, f) for a in split_args(code[m.end():close])]
        rep = None
        if n in FLOAT_BUILD:
            kind = 'd' if (n.startswith('double_') or n.startswith('math_') or n in ('float_to_double', 'int_to_double')) else 'f'
            if n in ('int_to_float', 'int_to_double'): kind = None
            la = [lit_arg(a, kind) if kind else a for a in args]
            if n in ('int_to_float', 'float_to_int', 'float_to_double', 'double_to_float', 'int_to_double', 'double_to_int'):
                la = [paren_if_needed(a) for a in la]
            if n in ('int_to_float', 'int_to_double'):   # the ARM routine converts a signed word
                at_ = expr_type(strip_casts(args[0]), f, local_types(f)) if not CAST.match(strip_parens(args[0])) else None
                cm_ = CAST.match(strip_parens(args[0]))
                if (at_ and at_.startswith('uint')) or (cm_ and cm_.group(0).strip('() ').startswith('uint')): la = ['(int32)' + la[0]]
            rep = FLOAT_BUILD[n].format(*la)
        elif n.startswith('thunk_'):
            rep = rewrite_calls('%s(%s)' % (n[6:], ', '.join(args)), f)
        elif n in ('helper_malloc', 'helper_malloc_2'): rep = 'operator new[](%s)' % args[0]
        elif n == 'helper_free': rep = 'operator delete[](%s)' % args[0]
        elif n == 'memcpy_word_aligned': rep = 'memcpy(%s)' % ', '.join(args)
        else:
            g = FUNCS[n]
            # float-typed parameters take float literals
            for i, (pt, pn) in enumerate(g.params):
                if i < len(args) and ENT.get(('var', n, pn)) in ('f', 'd'):
                    args[i] = lit_arg(args[i], ENT[('var', n, pn)])
                    if pt.endswith('*'): args[i] = re.sub(r'^\((?:const )?uint32 \*\)\s*', '', args[i])
                if i < len(args) and pt.endswith('*') and not pt.startswith('uint32'):
                    a2 = re.sub(r'^\((?:int32|void \*\*)\)\s*', '', args[i].strip())   # a pointer passed through an int32 / void ** cast
                    t = expr_type(a2, f, local_types(f))
                    if a2 != args[i].strip() or t in ('void *', 'void **', 'int32'):
                        args[i] = a2 if t == cpp_type(pt) or t == cpp_type(pt).replace('const ', '') else '(%s)%s' % (cpp_type(pt), a2)
            if g.kind in ('method', 'virtual'):
                si = g.self_index; obj = args[si]; rest = args[:si] + args[si + 1:]
                so = strip_casts(obj)
                if so in selfs or so == 'this':
                    rep = '%s(%s)' % (g.method, ', '.join(rest))
                    if g.method in local_types(f): rep = 'this->' + rep
                    if g.cls != f.cls and g.cls in ancestors(f.cls):
                        between = [f.cls] + ancestors(f.cls)[:ancestors(f.cls).index(g.cls)]
                        if any(h.method == g.method and h.cls in between for h in FUNCS.values()): rep = '%s::%s' % (g.cls, rep)
                else:
                    oc = obj
                    mm = CAST.match(strip_parens(obj))
                    if mm:
                        ct = mm.group(0).strip('() ').rstrip('* ').strip()
                        if ct in ('int32', 'void'): oc = strip_parens(strip_parens(obj)[mm.end():])
                    if oc.startswith('&'):
                        o = oc[1:].strip()
                        rep = '%s.%s(%s)' % (o if re.match(r'^[\w\->.\[\]]+$', o) else '(%s)' % o, g.method, ', '.join(rest))
                    else:
                        derived = [g.cls] + [d.name for d in CLASSES.values() if g.cls in ancestors(d.name)]
                        cm = CAST.match(strip_parens(oc))
                        if cm:
                            ct = cm.group(0).strip('() ').rstrip('* ').strip()
                            if STRUCT2CLASS.get(ct, ct) not in derived and ct in ancestors(g.cls) + [CLASSES[g.cls].struct]:
                                oc = '(%s *)%s' % (g.cls, strip_parens(oc)[cm.end():])
                        else:
                            ot = expr_type(oc, f, local_types(f))
                            otn = ot.rstrip('* ').strip() if ot else None
                            if ot is not None and STRUCT2CLASS.get(otn, otn) not in derived:
                                oc = '(%s *)%s' % (g.cls, oc)
                        hm = re.match(r'^&(.*)->screen$', oc)   # the Hud's Screen base
                        if hm and expr_type(hm.group(1), f, local_types(f)) == 'Hud *': oc = hm.group(1)
                        rep = '%s->%s(%s)' % (paren_if_needed(oc), g.method, ', '.join(rest))
            elif g.kind == 'static': rep = '%s::%s(%s)' % (g.cls, g.method, ', '.join(args))
            elif g.kind == 'ctor':
                first = strip_casts(args[0]); rest = args[1:]
                if re.match(r'^0x0$|^0$|^NULL$', first): rep = 'new %s(%s)' % (g.cls, ', '.join(rest))
                else: rep = 'new (%s) %s(%s)' % (args[0], g.cls, ', '.join(rest)); warn('placement new', f.name, n, args[0])
            elif g.kind in ('dtor', 'vdtor'):
                obj = args[0]; flag = args[1].strip() if len(args) > 1 else None
                if flag is None or flag == '0':
                    rep = '%s->~%s()' % (paren_if_needed(obj), g.cls)
                    if g.kind == 'vdtor': rep = '%s->~UIElement()' % paren_if_needed(obj)   # a virtual destructor: the dynamic one runs
                elif flag == '1': rep = 'delete %s' % paren_if_needed(obj)
                else: rep = '(%s ? (delete %s, 0) : (%s->~%s(), 0))' % (flag, paren_if_needed(obj), paren_if_needed(obj), g.cls); warn('destroy with a variable flag', f.name, n, flag)
            elif g.kind == 'math': rep = 'Math::%s(%s)' % (MATH_NAMES[n], ', '.join(args))
            else: rep = '%s(%s)' % (cpp_name(g), ', '.join(args))
        code = code[:m.start()] + rep + code[close + 1:]; pos = m.start() + len(rep)

def method_aliases(f):
    """locals that only alias the object: `Base *x;` + `x = (Base *)self;` (or declared with it) and never reassigned"""
    if f.kind not in ('method', 'virtual', 'dtor', 'vdtor', 'ctor') or not f.params: return {}
    p = f.params[f.self_index][1]
    bases = set([f.cls] + ancestors(f.cls) + [CLASSES[f.cls].struct] + [CLASSES[a].struct for a in ancestors(f.cls)])
    out = {}
    for m in re.finditer(r'\n  (\w+) = \((\w+) \*\)%s;\n' % p, f.body):
        if m.group(2) in bases and len(re.findall(r'\b%s = ' % m.group(1), f.body)) == 1: out[m.group(1)] = m.group(0)
    for m in re.finditer(r'\n  (\w+) \*(\w+) = \((\w+) \*\)%s;\n' % p, f.body):
        if m.group(3) in bases and len(re.findall(r'\b%s = ' % m.group(2), f.body)) == 1: out[m.group(2)] = m.group(0)
    return out

def rewrite_self(code, f):
    """self->x -> x (this->x when a local shadows it), (Base *)self -> this, self -> this"""
    if f.kind not in ('method', 'virtual', 'ctor', 'dtor', 'vdtor') or not f.params: return code
    fields = set(x.name for x in all_fields(f.cls))
    methods = set(FUNCS[n].method for n in FUNCS if FUNCS[n].cls in [f.cls] + ancestors(f.cls))
    lt = local_types(f); locals_ = set(lt) - self_names(f)
    selfs = '|'.join(sorted(self_names(f), key=len, reverse=True))
    base_names = '|'.join([f.cls] + ancestors(f.cls) + [CLASSES[f.cls].struct] + [CLASSES[a].struct for a in ancestors(f.cls)])
    if f.cls == 'Hud':
        code = re.sub(r'(?<![\w>.])(%s)->screen\.' % selfs, r'\1->', code)
        code = re.sub(r'\(\s*(?:Screen|UIElement)\s*\*\s*\)\s*&(%s)->screen\b' % selfs, r'\1', code)
        code = re.sub(r'&(%s)->screen\b' % selfs, r'\1', code)
    code = re.sub(r'\(\s*\(\s*(?:%s)\s*\*\s*\)\s*(%s)\s*\)->' % (base_names, selfs), r'\1->', code)
    code = re.sub(r'\(\s*(?:%s)\s*\*\s*\)\s*(%s)\b(?!\s*(?:->|\.|\[))' % (base_names, selfs), r'\1', code)
    def member(m):
        name = m.group(2)
        if name in locals_ or (name not in fields and name not in methods): return 'this->' + name
        return name
    code = re.sub(r'(?<![\w>.])(%s)->(\w+)' % selfs, member, code)
    code = re.sub(r'(?<![\w>.])(%s)\b(?!\s*->)' % selfs, 'this', code)
    for (cn, dn), bn in FIELD_ALIAS.items():
        if cn == f.cls or cn in ancestors(f.cls): code = re.sub(r'(?<![\w])%s\b' % dn, bn, code)
    return code

def rewrite_literals(code, f):
    """hex float bit patterns next to float-typed names -> float literals; ^ 0x80000000 -> negation"""
    lt = local_types(f)
    def kind_of(e):
        en = expr_entity(e, f, lt)
        if en is None: return None
        if en[0] == 'const': return CONST_ENT[en[1]][0]
        return ENT.get(en)
    def rep_assign(m):
        l, op, r = m.group(1), m.group(2), m.group(3)
        kl, kr = kind_of(l), kind_of(r)
        if kl in ('f', 'd') and re.match(r'^(0x[0-9a-fA-F]+|\d+)$', r): return '%s %s %s' % (l, op, lit_arg(r, kl))
        if kr in ('f', 'd') and re.match(r'^(0x[0-9a-fA-F]+|\d+)$', l): return '%s %s %s' % (lit_arg(l, kr), op, r)
        return m.group(0)
    def rep_ternary(m):
        l, cond, a, b = m.group(1), m.group(2), m.group(3), m.group(4)
        k = kind_of(l)
        if k in ('f', 'd'): return '%s = %s ? %s : %s;' % (l, cond, lit_arg(a, k), lit_arg(b, k))
        return m.group(0)
    code = re.sub(r'([\w\->.\[\]]+) = ([^;?]+) \? ([\w\->.\[\]]+) : ([\w\->.\[\]]+);', rep_ternary, code)
    code = re.sub(r'([\w\->.\[\]()]+)\s*(=|==|!=|<|>|<=|>=)\s*(0x[0-9a-fA-F]+|[\w\->.\[\]()]+)', rep_assign, code)
    code = re.sub(r'([\w\->.\[\]]+)\s*\^=\s*0x80000000', lambda m: ('%s = -%s' % (m.group(1), m.group(1))) if kind_of(m.group(1)) == 'f' else m.group(0), code)
    code = re.sub(r'([\w\->.\[\]]+)\s*\^\s*0x80000000', lambda m: ('-%s' % m.group(1)) if kind_of(m.group(1)) == 'f' else m.group(0), code)
    code = re.sub(r'([\w\->.\[\]]+)\s*&\s*0x7fffffff', lambda m: ('Math::fabsf(%s)' % m.group(1)) if kind_of(m.group(1)) == 'f' else m.group(0), code)
    rk = ENT.get(('ret', f.name))
    if rk in ('f', 'd'): code = re.sub(r'\breturn (0x[0-9a-fA-F]+|\d+);', lambda m: 'return %s;' % lit_arg(m.group(1), rk), code)
    return code

def rewrite_math_words(code, f):
    """the fdlibm routines: the words of a double through Math::highWord / lowWord / fromWords"""
    if f.kind != 'math': return code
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
    code = re.sub(r'([\w\[\]]+)\.high', r'Math::highWord(\1)', code)
    code = re.sub(r'([\w\[\]]+)\.low', r'Math::lowWord(\1)', code)
    code = re.sub(r'DOUBLE_IS_NAN\((\w+)\)', r'(\1 != \1)', code)
    code = re.sub(r'\(const double \*\)(\w+)', r'\1', code)
    return code

def rewrite_ctor(f):
    """the constructor's body: the allocation prologue goes, the base construction becomes the initialiser"""
    code = f.body; c = CLASSES[f.cls]; p = f.params[0][1]
    pro = re.compile(r'\n  if \(%s == \(\w+ \*\)0x0 && \(%s = (?:\(\w+ \*\))?helper_malloc_2?\((.*?)\)\) == \(\w+ \*\)0x0\)\s*return (?:%s|\(\w+ \*\)0x0);\n' % (p, p, p), re.S)
    m = pro.search(code)
    if not m:
        pro = re.compile(r'\n  if \(%s == \(\w+ \*\)0x0\) \{\s*%s = \(\w+ \*\)helper_malloc_2?\((.*?)\);\s*if \(%s == \(\w+ \*\)0x0\)\s*return (?:%s|\(\w+ \*\)0x0);\s*\}\n' % (p, p, p, p), re.S)
        m = pro.search(code)
    size = None
    if m: size = m.group(1); code = code[:m.start()] + '\n' + code[m.end():]
    else: warn('ctor without the allocation prologue', f.name)
    init = ''
    for name, text in method_aliases(f).items():
        f.aliases.add(name); code = code.replace(text, '\n', 1)
        code = re.sub(r'\n  (?:const )?\w+ \*%s;\n' % name, '\n', code)
    if c.base:
        bc = CLASSES[c.base]
        for bf in bc.methods:
            if bf.kind == 'ctor':
                cm = re.compile(r'\n  %s\((?:\((?:\w+) \*\))?(%s)(?:,(.*?))?\);\n' % (bf.name, '|'.join([p] + sorted(f.aliases))), re.S).search(code)
                if cm:
                    init = ' : %s(%s)' % (bc.name, (cm.group(2) or '').strip())
                    code = code[:cm.start()] + '\n' + code[cm.end():]
                else: warn('ctor: no base construction found', f.name, bf.name)
    code = re.sub(r'\n[^\n]*->vtable = \(const \w+ \*\)VTABLE_[0-9A-F]+;[^\n]*', '', code)
    code = re.sub(r'\n  return %s;\n\}$' % p, '\n}', code)
    code = re.sub(r'\breturn %s;' % p, 'return;', code)
    f.ctor_init = init; f.alloc_size = size
    return code

def rewrite_dtor(f):
    code = f.body; c = CLASSES[f.cls]; p = f.params[0][1]
    flag = f.params[1][1] if len(f.params) > 1 else 'freeIt'
    code = re.sub(r'\n  if \(%s != 0\)\s*helper_free\(%s\);[^\n]*\n' % (flag, p), '\n', code)
    code = re.sub(r'\n  if \(%s != 0\)\s*helper_free\(%s\);' % (flag, p), '\n', code)
    code = re.sub(r'\n  helper_free\(%s\);[^\n]*\n\}$' % p, '\n}', code)
    for name, text in method_aliases(f).items():
        f.aliases.add(name); code = code.replace(text, '\n', 1)
        code = re.sub(r'\n  (?:const )?\w+ \*%s;\n' % name, '\n', code)
    if c.base:
        bc = CLASSES[c.base]
        for bf in bc.methods:
            if bf.kind in ('dtor', 'vdtor'):
                cm = re.compile(r'\n  %s\((?:\(\w+ \*\))?(?:%s)(?:,0)?\);[^\n]*\n' % (bf.name, '|'.join([p] + sorted(f.aliases)))).search(code)
                if cm:
                    if code[cm.end():].strip() != '}': warn('dtor: base destruction is not the last statement', f.name)
                    code = code[:cm.start()] + '\n' + code[cm.end():]
                else: warn('dtor: no base destruction found', f.name, bf.name)
    if re.search(r'\b%s\b' % flag, code): warn('dtor still uses its flag', f.name, flag)
    return code

def rewrite_types(code, f):
    """local declarations: uint32 x -> float x for the float-typed locals; float64 -> double"""
    def decl(m):
        line = m.group(0)
        t = m.group(1); names = m.group(2)
        kinds = set()
        for v in names.split(','):
            v = re.sub(r'\[.*', '', v.strip().lstrip('* '))
            k = ENT.get(('var', f.name, v))
            if k: kinds.add(k)
        if len(kinds) > 1: warn('mixed declaration', f.name, line.strip()); return line
        if kinds: return line.replace(t, cpp_type(t, kinds.pop()), 1)
        return line
    code = re.sub(r'^(\s+(?:const )?(?:struct )?[A-Za-z_]\w*(?: \*+)?)\s+(\**[A-Za-z_]\w*(?:\[[^\]]*\])?(?:\s*,\s*\**\s*[A-Za-z_]\w*(?:\[[^\]]*\])?)*)\s*(;|=)', decl, code, flags=re.M)
    code = re.sub(r'\bfloat64\b', 'double', code)
    code = re.sub(r'\(undefined4\)', '(uint32)', code)
    code = re.sub(r'\bstruct (\w+) \*', r'\1 *', code)
    return code

INTERFACE_SIGS = {}   # method name -> list of param lists (without self), from every interface vtbl
for h in (brew_h, swv_h, types_h):
    for m in re.finditer(r'typedef struct (\w+Vtbl) \{(.*?)\n\} \1;', h, re.S):
        body = re.sub(r'/\*.*?\*/', '', m.group(2), flags=re.S)
        for sm in re.finditer(r'([\w\s\*]+?)\(\*(\w+)\)\s*\((.*?)\)\s*;', body, re.S):
            if '...' in sm.group(3): continue
            ps = parse_params(re.sub(r'\s+', ' ', sm.group(3)))[1:]
            INTERFACE_SIGS.setdefault(sm.group(2), []).append((m.group(1), ps))

def expr_type(e, f, lt):
    """the declared type of an lvalue expression, or None"""
    e = re.sub(r'\s+', '', strip_parens(e))
    if e.startswith('&'):
        t = expr_type(e[1:], f, lt)
        return None if t is None else t + ('' if t.endswith('*') else ' ') + '*'
    m = re.match(r'^([A-Za-z_]\w*)((?:->\w+|\.\w+|\[[^\]]*\])*)$', e)
    if not m: return None
    t = lt.get(m.group(1))
    if t is not None: t = cpp_type(t, ENT.get(('var', f.name, m.group(1))))
    if t is None:
        if m.group(1) == 'this' and f.cls: t = f.cls + ' *'
        elif f.cls and any(x.name == m.group(1) for x in all_fields(f.cls)):
            t = [x for x in all_fields(f.cls) if x.name == m.group(1)][0]
            t = (cpp_type(t.type, 'f' if t.is_float else None) + ('' if t.type.endswith('*') else ' ') + '*' * len(t.dims)) if not t.fptr else None
            if t is None: return None
        else: return None
    for p in re.findall(r'->\w+|\.\w+|\[[^\]]*\]', m.group(2)):
        t = t.replace('struct ', '').replace('const ', '').strip()
        if p[0] == '[':
            t = t[:-1].strip() if t.endswith('*') else None
            if t is None: return None
            continue
        st = STRUCTS.get(t.rstrip('* ').strip())
        if st is None: return None
        fl = [x for x in st['fields'] if x.name == p.lstrip('->.')]
        if not fl or fl[0].fptr: return None
        t = cpp_type(fl[0].type, 'f' if fl[0].is_float else None) + ('' if fl[0].type.endswith('*') else ' ') + '*' * len(fl[0].dims)
    return re.sub(r'\s+', ' ', t.replace('struct ', '')).replace(' *', ' *').strip()

STRUCT2CLASS = {}
for c in CLASSES.values():
    if c.struct not in STRUCT2CLASS or c.struct == c.name: STRUCT2CLASS[c.struct] = c.name
MENU_ONLY = set(x.name for x in CLASSES['MenuItem'].fields if not x.name.startswith('unknown_'))
def postfix_start(code, end):
    """the start of the postfix expression ending at end (exclusive): names, ->, ., [..], (..)"""
    i = end
    while i > 0:
        ch = code[i - 1]
        if ch.isalnum() or ch == '_': i -= 1
        elif ch in ')]':
            depth = 0; j = i
            while i > 0:
                i -= 1
                if code[i] in ')]': depth += 1
                elif code[i] in '([':
                    depth -= 1
                    if depth == 0: break
            if CAST.match(code[i:j]): i = j; break
        elif ch == '.' : i -= 1
        elif ch == '>' and i >= 2 and code[i - 2] == '-': i -= 2
        else: break
    return i
def fix_member_casts(code, f, lt):
    """a MenuItem field read through a UIElement pointer gets the cast the flattened C struct hid"""
    def uncast(m):
        t = expr_type(m.group(1), f, lt)
        tn = t.rstrip('* ').strip() if t else None
        if tn in CLASSES and 'UIElement' in ancestors(tn): return '%s->%s(' % (m.group(1), m.group(2))
        return m.group(0)
    code = re.sub(r'\(\(UIElement \*\)([\w\->.\[\]]+)\)->(\w+)\(', uncast, code)
    pos = 0
    while True:
        m = re.compile(r'->screen\.').search(code, pos)
        if not m: break
        pos = m.end()
        base = code[postfix_start(code, m.start()):m.start()]
        if base and expr_type(base, f, lt) == 'Hud *':
            code = code[:m.start()] + '->' + code[m.end():]; pos = m.start() + 2
    pos = 0
    while True:
        m = re.compile(r'->(\w+)\b').search(code, pos)
        if not m: return code
        pos = m.end()
        if m.group(1) not in MENU_ONLY: continue
        st = postfix_start(code, m.start())
        base = code[st:m.start()]
        if not base or not re.match(r'[A-Za-z_(]', base): continue
        if expr_type(base, f, lt) == 'UIElement *':
            rep = '((MenuItem *)%s)->%s' % (base, m.group(1))
            code = code[:st] + rep + code[m.end():]; pos = st + len(rep)

def fix_float_pointer_casts(code, f, lt):
    def rep(m):
        t = expr_type(m.group(2), f, lt)
        if t == 'float *': return '%s%s = (float *)' % (m.group(1), m.group(2))
        return m.group(0)
    return re.sub(r'((?:float \*)?)([\w\->.\[\]]+) = \(uint32 \*\)', rep, code)

METHOD_RET = {}   # C++ method name -> set of return kinds of the C functions behind it
for fn_ in FUNCS.values():
    if fn_.method: METHOD_RET.setdefault(fn_.method, set()).add(ENT.get(('ret', fn_.name)))
def fix_float_assign_casts(code, f, lt):
    """`x = (uint32)e;` with x a float: a float-valued e keeps its value (the C cast was the vtable slot's word type);
    a pointer e is the float's bits (the listing's register leftovers), Math::floatFromBits; an integer converts."""
    def rep(m):
        lhs, e = m.group(1), m.group(2)
        if expr_type(lhs, f, lt) != 'float': return m.group(0)
        cm = re.match(r'^[\w\->.\[\]()]*?(?:->|\.|::)(\w+)\($', e.split('(')[0] + '(') if '(' in e else None
        if cm and METHOD_RET.get(cm.group(1)) == {'f'}: return '%s = %s;' % (lhs, e)
        et = expr_type(e, f, lt)
        if et == 'float': return '%s = %s;' % (lhs, e)
        if et is not None and et.endswith('*'): return '%s = Math::floatFromBits((uint32)%s);' % (lhs, e)   # a pointer's bits
        return m.group(0)   # an integer value (a float_to_int result reused as a number): converted, as the C did
    return re.sub(r'([\w\->.\[\]]+) = \(uint32\)([^;]+);', rep, code)

def fix_void_results(code, f, lt):
    """void * results (operator new[], the helper table's GetAppInstance / malloc) assigned to typed pointers get the cast"""
    def rep(m):
        deref, lhs, rhs = m.group(1), m.group(2), m.group(3)
        t = expr_type(lhs, f, lt)
        if t and deref: t = t[:-1].strip() if t.endswith('*') else None
        if t and t.endswith('*') and t != 'void *': return '%s%s = (%s)%s' % (deref, lhs, t, rhs)
        return m.group(0)
    code = re.sub(r'(\*?)([\w\->.\[\]]+) = ((?:operator new\[\]|\(\*g_pHelperFuncs->(?:GetAppInstance|malloc|realloc)\))\()', rep, code)
    rt = ret_type(f)
    if rt.endswith('*') and rt != 'void *':
        code = re.sub(r'return ((?:operator new\[\]|\(\*g_pHelperFuncs->(?:GetAppInstance|malloc|realloc)\))\()', r'return (%s)\1' % rt, code)
    return code

HELPER_SIGS = {}
_hm = re.search(r'typedef struct AEEHelperFuncs \{(.*?)\n\} AEEHelperFuncs;', brew_h, re.S)
for sm in re.finditer(r'([\w\s\*]+?)\(\*(\w+)\)\s*\((.*?)\)\s*;', re.sub(r'/\*.*?\*/', '', _hm.group(1), flags=re.S), re.S):
    ps = re.sub(r'\s+', ' ', sm.group(3))
    HELPER_SIGS[sm.group(2)] = (parse_params(ps.replace(', ...', '').replace(',...', '')), '...' in ps)
def fix_helper_args(code, f, lt):
    pos = 0
    while True:
        m = re.compile(r'\(\*g_pHelperFuncs->(\w+)\)\(').search(code, pos)
        if not m: return code
        try: close = match_paren(code, m.end() - 1)
        except ValueError: pos = m.end(); continue
        args = split_args(code[m.end():close]); sig = HELPER_SIGS.get(m.group(1))
        ps, variadic = sig if sig else (None, False)
        if ps and (len(ps) == len(args) or (variadic and len(args) >= len(ps))):
            for i, (pt, pn) in enumerate(ps):
                a = args[i].strip()
                if pt.endswith('*') and pt not in ('void *', 'const void *'):
                    a2 = re.sub(r'^\(int32\)\s*', '', a)
                    t = expr_type(a2, f, lt)
                    if a2 != a or t in ('void *', 'void **', 'int32', 'uint32'): a = '(%s)%s' % (pt, a2) if t != pt else a2
                args[i] = a
            rep = '(*g_pHelperFuncs->%s)(%s)' % (m.group(1), ', '.join(args))
            code = code[:m.start()] + rep + code[close + 1:]; pos = m.start() + len(rep)
        else: pos = close + 1

def fix_interface_args(code, f, lt):
    """casts the C compiler let pass on interface calls: void ** out-parameters, enum class ids, float slots"""
    pos = 0
    while True:
        m = re.compile(r'->([A-Z]\w*)\(').search(code, pos)
        if not m: return code
        try: close = match_paren(code, m.end() - 1)
        except ValueError: pos = m.end(); continue
        args = split_args(code[m.end():close])
        sigs = [(v, ps) for v, ps in INTERFACE_SIGS.get(m.group(1), []) if len(ps) == len(args)]
        # the engine class the call is cast to decides among the overloads
        em = re.search(r'\(\(ISwerve(\w+) \*\)[^()]*\)$', code[:m.start()])
        if em:
            dv, dps = engine_slot_params('Swerve%sVtbl' % em.group(1), m.group(1))
            if dps is not None: sigs = [(dv, dps)]
        if sigs:
            v, ps = sigs[0]
            for i, (pt, pn) in enumerate(ps):
                a = args[i].strip()
                if pt == 'void **' and not a.startswith('(void **)'): args[i] = '(void **)' + a
                elif pt in ('SwerveClassId', 'AEECLSID') and re.match(r'^\d+$|^0x[0-9a-fA-F]+$', a) and pt == 'SwerveClassId': args[i] = '(SwerveClassId)' + a
                elif ENT.get(('slot', v, m.group(1), i)) == 'f': args[i] = lit_arg(a, 'f')
            rep = '->%s(%s)' % (m.group(1), ', '.join(x.strip() for x in args))
            code = code[:m.start()] + rep + code[close + 1:]; pos = m.start() + len(rep)
        else: pos = close + 1

def drop_unused_locals(code, f):
    def rep(m):
        name = m.group(2).lstrip('*')
        if len(re.findall(r'(?<![\w>.])%s\b' % re.escape(name), code)) == 1: return ''
        return m.group(0)
    return re.sub(r'\n(\s+(?:const )?(?!return\b|goto\b|delete\b|else\b|break\b|continue\b)[A-Za-z_]\w*(?: \*+)?\s+)(\**[A-Za-z_]\w*)(\[[^\]]*\])?;[^\n]*', rep, code)

BARE_NAMES = re.compile(r'(?<![\w>.:])(' + '|'.join(sorted((n for n in FUNCS if FUNCS[n].kind not in ('drop',)), key=len, reverse=True)) + r')\b(?!\s*\()')
def fix_bare_names(code):
    def rep(m):
        g = FUNCS[m.group(1)]
        return cpp_name(g) if g.kind != 'math' else 'Math::' + MATH_NAMES[g.name]
    return BARE_NAMES.sub(rep, code)

def mask(text):
    """comments and string / char literals replaced by placeholders, so the rewrites see only code"""
    parts = []; out = []
    for is_code, t in segments(text):
        if is_code: out.append(t)
        else: out.append('\x01%d\x01' % len(parts)); parts.append(t)
    return ''.join(out), parts
def unmask(code, parts):
    return re.sub(r'\x01(\d+)\x01', lambda m: parts[int(m.group(1))], code)

SUSPECT = []
def convert_body(f):
    if f.kind == 'ctor': code = rewrite_ctor(f)
    elif f.kind in ('dtor', 'vdtor'): code = rewrite_dtor(f)
    else:
        code = f.body
        for name, text in method_aliases(f).items():
            f.aliases.add(name); code = code.replace(text, '\n', 1)
            code = re.sub(r'\n  (?:const )?\w+ \*%s;\n' % name, '\n', code)
    code = re.sub(r'\n[^\n]*->vtable = \(const \w+ \*\)VTABLE_[0-9A-F]+;[^\n]*', '', code)   # the compiler's vptr stores
    code, parts = mask(code)
    code = re.sub(r'\bWORD_HEXADECIMAL_([0-9A-F]{8})\b', lambda m: '0x' + m.group(1), code)
    lt = local_types(f)
    code = re.sub(r'(?<![\w>.])memset\(([^;]*?),([^;,]*?)\);', r'memset(\1, 0,\2);', code)   # the module's memset is a memclr
    code = re.sub(r'\n[^\n]*\*\(int32 \*\)\w+ = \(int32\)VTABLE_[0-9A-F]+;', '', code)
    code = re.sub(r'\((?:int|uint32|int32) \*\)0x0\b', '0', code)
    code = rewrite_compares(code)
    code = rewrite_div(code)
    code = rewrite_interface_calls(code)
    code = rewrite_literals(code, f)
    code = rewrite_math_words(code, f)
    code = rewrite_self(code, f)
    code = rewrite_calls(code, f)
    code = fix_member_casts(code, f, lt)
    code = fix_interface_args(code, f, lt)
    code = fix_helper_args(code, f, lt)
    code = fix_void_results(code, f, lt)
    code = fix_float_pointer_casts(code, f, lt)
    code = fix_float_assign_casts(code, f, lt)
    code = fix_bare_names(code)
    code = re.sub(r'(?<![\w>.])memcpy\(([^,;]*?),\s*\(int32\)', r'memcpy(\1, ', code)
    code = drop_unused_locals(code, f)
    # the compiler's division-by-zero check of a discarded remainder, and errno
    code = re.sub(r'\n\s*rt_div0\([^;]*\);', '', code)
    code = re.sub(r'\n(\s*)set_errno\((\w+)\);', r'\n\1/* errno = \2 in the original (set_errno) */', code)
    # UI destruction: ((UIElement *)p)->~UIElement(); operator delete[](p); -> delete (UIElement *)p;
    code = re.sub(r'\(\(UIElement \*\)([\w\->.\[\]]+)\)->~UIElement\(\);(\s*(?:\x01\d+\x01)?)\s*operator delete\[\]\(\1\);', r'delete (UIElement *)\1;\2', code)
    code = re.sub(r'([\w\->.\[\]]+)->~UIElement\(\);(\s*(?:\x01\d+\x01)?)\s*operator delete\[\]\(\1\);', r'delete \1;\2', code)
    code = re.sub(r'\(int32\)\(int32\)', '(int32)', code)
    code = re.sub(r'(\bscale\([^;]*?\))\.low\b', r'\1', code)
    if 'scale(' in code and '.high' in code: warn('scale(...).high used', f.name)
    code = re.sub(r'\(float\)\(float\)', '(float)', code)
    code = re.sub(r'\(double\)\(double\)', '(double)', code)
    # a float-typed local used as an integer
    for m in re.finditer(r'\((?:int32|uint32)\)(\w+)\b', code):
        if ENT.get(('var', f.name, m.group(1))) == 'f' and lt.get(m.group(1), '').startswith('uint32'):
            SUSPECT.append('%s: float local %s used as an integer' % (f.name, m.group(1)))
    for m in re.finditer(r'\b(0x[0-9a-fA-F]{7,8})\b', code):
        v = int(m.group(1), 16)
        if v not in (0x80000000, 0x7fffffff, 0xffffffff, 0xffffc000, 0xffffff00, 0x7ff00000, 0x3ff00000, 0xff000000, 0xffff0000, 0x7fffff) and not (0x7f000000 <= v <= 0x7fffffff) and f.kind != 'math' and f.kind != 'glue':
            SUSPECT.append('%s: hex literal %s (a float bit pattern?)' % (f.name, m.group(1)))
    code = unmask(code, parts)
    code = rewrite_types(code, f)
    code = re.sub(r'\n\n\n+', '\n\n', code)
    return code

# ---------------------------------------------------------------- emit
def banner_and_comment(f):
    return f.banner + (f.comment + '\n' if f.comment.strip() else '')

def signature(f, in_class=False):
    params = param_decls(f)
    if f.kind == 'ctor': return ('%s(%s)' % (f.cls, params)) if in_class else '%s::%s(%s)' % (f.cls, f.cls, params)
    if f.kind in ('dtor', 'vdtor'):
        if in_class: return '%s~%s()' % ('virtual ' if f.kind == 'vdtor' else '', f.cls)
        return '%s::~%s()' % (f.cls, f.cls)
    ret = ret_type(f)
    if in_class:
        pre = 'virtual ' if f.kind == 'virtual' else ('static ' if f.kind == 'static' else '')
        return '%s%s%s%s(%s)' % (pre, ret, '' if ret.endswith('*') else ' ', f.method, params)
    name = cpp_name(f)
    if f.kind == 'math': name = 'Math::' + MATH_NAMES[f.name]
    return '%s%s%s(%s)' % (ret, '' if ret.endswith('*') else ' ', name, params)

FILES = collections.OrderedDict()   # file -> [Func]
CLASS_FILE = {'UIElement': 'ui_element', 'MenuItem': 'menu_item', 'TextLine': 'text_line', 'TextBox': 'text_box', 'Screen': 'screen', 'Hud': 'hud',
              'Hitsphere': 'hitsphere', 'Enemy': 'enemy', 'LevelObject': 'level_object', 'MotionEntity': 'motion_entity', 'Camera': 'camera',
              'Character': 'character', 'CombatRegion': 'combat_region', 'BossCombatRegion': 'boss_combat_region', 'Game': 'game',
              'ScreenStack': 'screen_stack', 'WebRequest': 'web_request', 'ScriptCommand': 'script_command', 'ScriptSequence': 'script_sequence',
              'ItemDrops': 'item_drops', 'Progress': 'progress', 'Animations': 'animations', 'CollisionShape': 'collision_shape',
              'TextStyle': 'text_style', 'Intro': 'intro', 'TextTable': 'text_table', 'UIList': 'ui_list', 'SoundSet': 'sound_set',
              'SoundEntry': 'sound_set', 'AppContext': 'app_context', 'KHApp': 'kh_app'}
for f in FUNCS.values():
    if f.kind == 'drop': continue
    if f.kind == 'math': fn = 'math'
    elif f.kind == 'glue': fn = 'brew_glue'
    elif f.cls: fn = CLASS_FILE[f.cls]
    else: fn = 'kh_free'
    FILES.setdefault(fn, []).append(f)

HEADER_TOP = '''/*
 * kh_mod.hpp - kh.mod (applet 0x01026191) as C++: the classes of the game and the applet.
 *
 * Generated from the C listing (kh_mod.c, kh_mod.h, kh_types.h) by the conversion described in README.md.
 * Every class keeps the layout of the object in the binary (layout_check.cpp holds the sizes and offsets);
 * the methods' comments are the listing's and name the functions by their C names (NAMES.md maps them).
 */
#ifndef KH_MOD_HPP
#define KH_MOD_HPP

#include "../brew/brew.hpp"
#include "../brew/swerve.hpp"
#include "../rt/rt.hpp"
#include "kh_data.hpp"

'''

def emit_header():
    out = [HEADER_TOP]
    for c in CLASSES.values(): out.append('struct %s;\n' % c.name)
    out.append('\n')
    for m in re.finditer(r'^typedef enum \w+ \{.*?\n\} \w+;[^\n]*\n', types_h, re.M | re.S): out.append(m.group(0) + '\n')
    for sname, st in STRUCTS.items():
        if sname in STRUCT_CLASS or sname.endswith('Vtbl') or sname == 'IBase': continue
        m = re.search(r'typedef struct %s \{.*?\n\}\s*%s;[^\n]*\n' % (sname, sname), types_h, re.S)
        text = m.group(0)
        for fl in st['fields']:
            if fl.is_float: text = re.sub(r'\n(\s*)uint32(\s+\*?%s\b)' % fl.name, r'\n\1float \2', text)
        out.append(re.sub(r'(?<!typedef )struct ', '', text) + '\n')
    for m in re.finditer(r'^typedef .*?\(\*\w+\)\(.*?\);\n', types_h, re.M): out.append(m.group(0))
    out.append('\n')
    for c in CLASSES.values():
        out.append('struct %s%s {\n' % (c.name, ' : public %s' % c.base if c.base else ''))
        ctors = [f for f in c.methods if f.kind == 'ctor']; dtors = [f for f in c.methods if f.kind in ('dtor', 'vdtor')]
        virt = [f for f in c.methods if f.kind == 'virtual']
        if c.vtable: virt.sort(key=lambda f: VTABLES[c.vtable].index(f.name))
        meth = [f for f in c.methods if f.kind == 'method']; stat = [f for f in c.methods if f.kind == 'static']
        for group in (ctors, dtors, virt, meth, stat):
            for f in group:
                out.append('    %s;   /* %s, 0x%08X */\n' % (signature(f, True), f.name, f.addr))
            if group: out.append('\n')
        for fl in c.fields:
            d = fl.decl()
            if fl.is_float: d = re.sub(r'^uint32\b', 'float', d)
            d = d.replace('struct ', '')
            com = (fl.comment or '').replace('\n', '\n' + ' ' * 4)
            out.append('    %s;%s\n' % (d, (' ' * max(1, 30 - len(d)) + com) if com else ''))
        out.append('};\n\n')
    out.append('/* ---- the fdlibm routines of the module (the C library\'s acos, sin, cos, sqrt), see math.cpp ---- */\nnamespace Math {\n')
    for f in FUNCS.values():
        if f.kind == 'math':
            ret = ret_type(f)
            out.append('    %s%s%s(%s);   /* %s, 0x%08X */\n' % (ret, '' if ret.endswith('*') else ' ', MATH_NAMES[f.name], param_decls(f), f.name, f.addr))
    out.append('}\n\n/* ---- the BREW glue (AEEModGen.c / AEEAppGen.c and the applet\'s event handlers), see brew_glue.cpp ---- */\n')
    for f in FUNCS.values():
        if f.kind in ('glue', 'free'):
            out.append('%s%s;   /* 0x%08X */\n' % ('extern "C" ' if f.name == 'AEEMod_Load' else '', signature(f), f.addr))
    out.append('\n#endif /* KH_MOD_HPP */\n')
    return ''.join(out)

def emit_source(fn, funcs):
    out = ['/* %s.cpp - %s */\n#include "kh_mod.hpp"\n\n' % (fn, ', '.join(sorted(set(f.cls for f in funcs if f.cls)) or ['free functions']))]
    for f in funcs:
        out.append(banner_and_comment(f))
        sig = signature(f)
        if f.kind == 'glue' and f.name == 'AEEMod_Load': sig = 'extern "C" ' + sig
        body = convert_body(f)
        if f.kind == 'ctor': sig += f.ctor_init + ('   /* %s bytes */' % f.alloc_size if f.alloc_size else '')
        out.append(sig + '\n' + body + '\n\n')
    return ''.join(out)

def emit_names():
    rows = ['| C name | C++ | address |', '|---|---|---|']
    for f in FUNCS.values():
        if f.kind == 'drop': how = 'dropped (%s)' % ('the compiler\'s run-time' if f.name in RUNTIME else 'a thunk, calls go to the target')
        elif f.kind == 'math': how = '`Math::%s`' % MATH_NAMES[f.name]
        else: how = '`%s`' % cpp_name(f)
        rows.append('| `%s` | %s | 0x%08X |' % (f.name, how, f.addr))
    return '# kh.mod: the C listing\'s functions and their C++ forms\n\n' + '\n'.join(rows) + '\n'

def emit_layout_check():
    out = ['/* layout_check.cpp - the classes keep the binary\'s object layout: compiled, never run (a wrong size or offset\n   is a compile error). */\n#include "kh_mod.hpp"\n#define CHECK2(c, n) typedef char check_##n[(c) ? 1 : -1]\n#define CHECK1(c, n) CHECK2(c, n)\n#define CHECK(c) CHECK1(c, __LINE__)\n#define OFFSET(T, f) ((unsigned long)&((T *)1024)->f - 1024)\n']
    for c in CLASSES.values():
        out.append('CHECK(sizeof(%s) == 0x%x);\n' % (c.name, c.size))
        for fl in c.fields:
            if fl.offset is not None and not fl.name.startswith('unknown_'): out.append('CHECK(OFFSET(%s, %s) == 0x%x);\n' % (c.name, fl.name, fl.offset))
    return ''.join(out)

# ---- brew.hpp / swerve.hpp: the interfaces as abstract classes
SLOT_RE = re.compile(r'([A-Za-z_][\w \*]*?)\s*\(\s*\*\s*(\w+)\s*\)\s*\(([^;]*?)\)\s*;', re.S)
def interface_class(name, body, fields, base=None, comment=''):
    """body: the vtbl struct's body; fields: the object's own fields after pvt"""
    def slot(m):
        ret, mname, params = m.group(1).strip(), m.group(2), m.group(3)
        params = re.sub(r'^\s*(?:const )?\w+\s*\*\s*\w+\s*(,\s*|$)', '', params, count=1, flags=re.S)
        params = re.sub(r'\s*\n\s*', ' ', params).strip()
        return 'virtual %s%s%s(%s) = 0;' % (ret, '' if ret.endswith('*') else ' ', mname, params)
    body = re.sub(r'^\s*(?:ISwerveObjectVtbl object|Swerve\w+Vtbl base);[^\n]*\n', '', body, flags=re.M)
    body = SLOT_RE.sub(slot, body)
    body = re.sub(r'\bISwerveObject \*\*ppo\b', 'ISwerveObject **ppo', body)
    out = 'struct %s%s {%s\n%s' % (name, ' : public %s' % base if base else '', comment, body.rstrip('\n') + '\n')
    if fields.strip(): out += '\n' + fields.rstrip('\n') + '\n'
    return out + '};\n'

def convert_interfaces(text, skip=()):
    """typedef struct IXVtbl {...} IXVtbl;\\nstruct IX { const IXVtbl *pvt; fields };  ->  struct IX { virtuals; fields };"""
    rx = re.compile(r'typedef struct (\w+)Vtbl \{(.*?)\n\} \1Vtbl;\n(/\*.*?\*/\n)?struct \1 \{(.*?)\};', re.S)
    def rep(m):
        name = m.group(1)
        if name in skip: return m.group(0)
        fields = m.group(4)
        fields = re.sub(r'\s*const \w+Vtbl \*pvt;[^\n]*', '', fields, count=1)
        fields = '\n'.join('    ' + l.strip() for l in fields.strip().split('\n') if l.strip()) if fields.strip() else ''
        if m.group(3): fields = m.group(3).rstrip('\n') + '\n' + fields if fields else m.group(3)
        return interface_class(name, m.group(2), fields)
    return rx.sub(rep, text)

def emit_brew():
    text = brew_h
    text = text.replace('#ifndef BREW_TYPES_H', '#ifndef BREW_HPP').replace('#define BREW_TYPES_H', '#define BREW_HPP').replace('#endif /* BREW_TYPES_H */', '#endif /* BREW_HPP */')
    text = re.sub(r'^/\*\n \* brew_types\.h - (.*?)\*/', lambda m: '/*\n * brew.hpp - \\1 *\n * The C++ form of brew_types.h: each interface is an abstract class whose pure virtual methods are the\n * vtable\'s slots in order (gcc lays a single-inheritance class out as BREW does: the vtable pointer first,\n * one slot per method in declaration order), so `po->Method(args)` is the C `(*po->pvt->Method)(po, args)`.\n * IModule, IApplet and IHeap, which this module implements itself (AEEModGen.c / AEEAppGen.c build their\n * vtables by hand), keep the C form with inline forwarders.\n */'.replace('\\1', m.group(1).replace('\\', '\\\\')), text, count=1, flags=re.S)
    text = convert_interfaces(text, skip=('IModule', 'IApplet', 'IHeap'))
    # the implemented interfaces: inline forwarders
    def fwd(m):
        name, body, fields = m.group(1), m.group(2), m.group(3)
        fw = ''
        for s in SLOT_RE.finditer(body):
            ret, mname, params = s.group(1).strip(), s.group(2), s.group(3)
            ps = parse_params(re.sub(r'\s*\n\s*', ' ', params))
            rest = ps[1:]
            fw += '    %s%s%s(%s) { return pvt->%s(%s); }\n' % (ret, '' if ret.endswith('*') else ' ', mname, ', '.join('%s %s' % (t, n) for t, n in rest), mname, ', '.join(['this'] + [n for t, n in rest]))
        return 'typedef struct %sVtbl {%s\n} %sVtbl;\nstruct %s {%s\n%s};' % (name, body, name, name, fields.rstrip(), fw)
    text = re.sub(r'typedef struct (IModule|IApplet|IHeap)Vtbl \{(.*?)\n\} \1Vtbl;\nstruct \1 \{(.*?)\};', fwd, text, flags=re.S)
    text = text.replace('typedef struct IHeapVtbl { uint32 (*AddRef)(IHeap *po); uint32 (*Release)(IHeap *po); } IHeapVtbl;\nstruct IHeap { const IHeapVtbl *pvt; };',
                        'typedef struct IHeapVtbl { uint32 (*AddRef)(IHeap *po); uint32 (*Release)(IHeap *po); } IHeapVtbl;\nstruct IHeap {\n    const IHeapVtbl *pvt;\n    uint32 AddRef() { return pvt->AddRef(this); }\n    uint32 Release() { return pvt->Release(this); }\n};')
    return text

def emit_swerve():
    end = swv_h.index('/* ---- extension objects')
    text = swv_h[:end]
    text = re.sub(r'^/\*\n \* swv_types\.h - .*?\*/\n', '/*\n * swerve.hpp - the Swerve engine (swv21brew.mod) as kh.mod sees it: the class ids, errors and the ISwerve /\n * ISwerveObject / IGraphics3D interfaces of swv_types.h, and the per-class object interfaces of kh_types.h\n * (the Swerve*Vtbl tables), each an abstract class deriving from its JSR-184 parent: the vtable pointer first\n * and one slot per method in declaration order, as the engine\'s swv_InitVtbl_* tables lay them out.\n */\n', text, count=1, flags=re.S)
    text = text.replace('#ifndef SWV_TYPES_H', '#ifndef SWERVE_HPP').replace('#define SWV_TYPES_H', '#define SWERVE_HPP')
    text = re.sub(r'#include "[^"]*"\n', '', text)
    text = '#include "brew.hpp"\n'.join(text.split('#define SWERVE_HPP\n', 1)[0:1]) + '#define SWERVE_HPP\n\n#include "brew.hpp"\n' + text.split('#define SWERVE_HPP\n', 1)[1] if '#define SWERVE_HPP\n' in text else text
    text = convert_interfaces(text)
    text = re.sub(r'\n\n\n+', '\n\n', text)
    # the per-class interfaces from kh_types.h
    out = [text.rstrip('\n'), '\n\nstruct SwerveGlobals;   /* the engine\'s globals (swv21brew.h); kh.mod only keeps the pointer */\n',
           'typedef IGraphics3D ISwerveTarget;   /* the name kh_mod.c uses for the Graphics3D interface (kh_types.h) */\n']
    start = types_h.index('/* ---- The Swerve object classes\' vtables')
    block = types_h[start:]
    endm = re.search(r'\n\} SwerveVertexArrayVtbl;[^\n]*\n', block)
    block = block[:endm.end()]
    head, rest = block.split('\n', 1)
    # the block's leading comment
    hc = re.match(r'(/\*.*?\*/\n)', block, re.S)
    out.append('\n' + hc.group(1).replace('The Swerve object classes\' vtables (the ISwerveObject pvt of each class', 'The Swerve object classes (one abstract class per Swerve*Vtbl table of kh_types.h') + '\n')
    rest = block[hc.end():]
    rx = re.compile(r'(/\*[^\n]*\*/\n)?typedef struct Swerve(\w+)Vtbl \{\n(\s*(?:ISwerveObjectVtbl object|Swerve(\w+)Vtbl base);[^\n]*\n)(.*?)\n\} Swerve\2Vtbl;([^\n]*)\n', re.S)
    for m in rx.finditer(rest):
        pre, name, basel, base, body, tail = m.groups()
        vt = 'Swerve%sVtbl' % name
        def retype(sm):
            mname = sm.group(2); ps = split_args(sm.group(3))
            if not ps: return sm.group(0)
            out = [ps[0]]
            for i, p in enumerate(ps[1:]):
                if ENT.get(('slot', vt, mname, i)) == 'f': p = re.sub(r'\buint32\b', 'float', p)
                out.append(p)
            return '%s(*%s)(%s);' % (sm.group(1), mname, ','.join(out))
        body = SLOT_RE.sub(retype, body)
        bname = 'ISwerveObject' if base is None else 'ISwerve' + base
        out.append((pre or '') + interface_class('ISwerve' + name, body, '', base=bname, comment=tail) + '\n')
    out.append('\n#endif /* SWERVE_HPP */\n')
    return ''.join(out)

# ---- kh_data.hpp: the constants and read-only data
def emit_data():
    text = mod_h
    # drop: the runtime's types and macros, the prototypes, the vtables, the helper pointer
    text = re.sub(r'\ntypedef uint64 undefined8;\n', '\n', text)
    text = re.sub(r'/\* The carry out of a \+ b;.*?\n\};\n', '', text, count=1, flags=re.S)
    text = re.sub(r'/\* AEEHelperFuncs pointer stored by khvcemu.*?\n/\* ---- Literal-pool words', '/* ---- Literal-pool words', text, count=1, flags=re.S)
    text = re.sub(r'\n/\* ---- The relative vtables.*?\n\};\n\n', '\n', text, count=1, flags=re.S)
    text = text.replace('#ifndef KH_MOD_H', '#ifndef KH_DATA_HPP').replace('#define KH_MOD_H', '#define KH_DATA_HPP').replace('#endif /* KH_MOD_H */', '#endif /* KH_DATA_HPP */')
    text = re.sub(r'#include "[^"]*"\n', '', text)
    text = re.sub(r'^/\*\n \* kh_mod\.h - kh\.mod \(applet 0x01026191\): types, globals and prototypes\n', '/*\n * kh_data.hpp - kh.mod (applet 0x01026191): the named constants and the read-only data (from kh_mod.h)\n *\n * The float constants (FLOAT_*) and the double constants (the *_LOW_WORD / *_HIGH_WORD pairs) are typed\n * float / double here; the arrays the code reads as floats or doubles are typed so too.\n', text, count=1)
    # the FLOAT_ defines -> float constants
    def fl(m):
        return 'static const float %s = %s;%s' % (m.group(1), float_lit(int(m.group(2), 16)), m.group(3))
    text = re.sub(r'#define (FLOAT_\w+) (0x[0-9A-Fa-f]{8})u?([^\n]*)', fl, text)
    # float64 objects -> doubles
    def dconst(name, lo, hi, pre=' '):
        d = struct.unpack('<d', struct.pack('<II', lo, hi))[0]
        if d != d or d in (float('inf'), float('-inf')):
            return ('static const union { uint32 words[2]; double value; } %s_BITS = { { 0x%08Xu, 0x%08Xu } };\n'
                    '#define %s (%s_BITS.value)   /* %s: not a finite double, so built from its words */' % (name, lo, hi, name, name, 'a NaN' if d != d else 'an infinity'))
        return 'static const double %s =%s%s;' % (name, pre, double_lit(lo, hi))
    def f64(m):
        name = m.group(1)
        lo, hi = DOUBLE_CONSTS[name]
        return dconst(name, lo, hi, m.group(2))
    text = re.sub(r'static const float64 (\w+) =(\s*(?:/\*[^*]*\*/\s*)?)\{ \1_LOW_WORD, \1_HIGH_WORD \};', f64, text)
    # the double constants without an object
    missing = [k for k in DOUBLE_CONSTS if not re.search(r'static const double %s\b|%s_BITS\b' % (k, k), text)]
    text = text.replace('#endif /* KH_DATA_HPP */', '/* The doubles the code builds from their words (MAKE_WORDS of the *_HIGH_WORD / *_LOW_WORD pairs above). */\n' +
                        ''.join(dconst(k, *DOUBLE_CONSTS[k]) + '\n' for k in missing) + '\n#endif /* KH_DATA_HPP */')
    # arrays of floats / doubles
    def arr(m):
        name, n, comment, body, tail = m.group(1), int(m.group(2)), m.group(3), m.group(4), m.group(5)
        if '/*' in comment and '*/' not in comment:   # the header comment runs into the body
            k = body.index('*/') + 2
            comment, body = comment + '\n' + body[:k], body[k:]
        words = [int(w, 0) for w in re.findall(r'0x[0-9A-Fa-f]+|\d+', re.sub(r'/\*.*?\*/', '', body, flags=re.S))]
        if name in DOUBLE_TABLES:
            vals = [double_lit(words[i], words[i + 1]) for i in range(0, len(words), 2)]
            return 'static const double %s[%d] = {%s\n  %s\n};%s' % (name, n // 2, comment, ', '.join(vals), tail)
        if re.search(r'\bfloats?\b', comment) or ENT.get(('table', name)) == 'f':
            vals = [float_lit(w) for w in words]
            return 'static const float %s[%d] = {%s\n  %s\n};%s' % (name, n, comment, ', '.join(vals), tail)
        return m.group(0)
    text = re.sub(r'static const uint32 (\w+)\[(\d+)\] = \{([^\n]*)\n(.*?)\n\};([^\n]*)', arr, text, flags=re.S)
    return text

# ---- the run-time support
RT_HPP = r'''/*
 * rt.hpp - the run-time support of the C++ modules: what the compiler and the language need and the
 * original compiler's library provided (operator new / delete over the BREW helper table, memcpy and
 * memset, the pure-virtual trap), plus the instruction helpers of rt/insn.S and the IEEE routines the
 * fdlibm code calls (sqrt, remainder).
 */
#ifndef KHVC_RT_HPP
#define KHVC_RT_HPP

#include "../brew/brew.hpp"

typedef __SIZE_TYPE__ size_t;
#ifndef NULL
#define NULL 0
#endif

extern "C" {
/* The AEEHelperFuncs pointer: the word before the image (ld/module.ld.in puts it at __image_base - 4). */
extern AEEHelperFuncs *g_pHelperFuncs;
void *memcpy(void *dst, const void *src, size_t n);
void *memset(void *dst, int value, size_t n);
/* Privileged CPU instructions as functions (rt/insn.S), used by engine_memory_set_caching. */
uint32 cpsr_read(void);
void cpsr_write_control(uint32 value);
uint32 cp15_read_translation_base(void);
uint32 cp15_read_domain_access(void);
void cp15_write_domain_access(uint32 value);
int32 cp15_dcache_test_clean_invalidate(void);
void cp15_invalidate_data_tlb(uint32 address);
int software_interrupt(int number);
}

/* Non-throwing allocation: a failed `new T(...)` is a null pointer and no constructor runs, as the
   listing's `if (self == 0 && (self = helper_malloc(size)) == 0) return 0;` prologues did. */
void *operator new(size_t size) throw();
void *operator new[](size_t size) throw();
void operator delete(void *p) throw();
void operator delete[](void *p) throw();
inline void *operator new(size_t, void *where) throw() { return where; }

namespace Math {
    double fromWords(uint32 high, uint32 low);
    uint32 highWord(double x);
    uint32 lowWord(double x);
    float fabsf(float x);
    float floatFromBits(uint32 bits);   /* the float whose representation is `bits` (a register leftover the listing kept) */
    uint32 floatBits(float x);
    double ieeeSqrt(double x);          /* IEEE-754 sqrt, correctly rounded (fdlibm e_sqrt.c) */
    double fmod(double x, double y);    /* fdlibm e_fmod.c */
    double remainder(double x, double p); /* IEEE remainder, fdlibm e_remainder.c */
}

#endif /* KHVC_RT_HPP */
'''

RT_CPP = r'''/* rt.cpp - the run-time support, see rt.hpp. */
#include "rt.hpp"

/* operator new / delete: the BREW helper table's malloc and free, as the module's helper_malloc
   (0x0010CF4C), helper_malloc_2 (0x0010CF64) and helper_free (0x0010C290) wrapped them. */
void *operator new(size_t size) throw() { return (*g_pHelperFuncs->malloc)(size); }
void *operator new[](size_t size) throw() { return (*g_pHelperFuncs->malloc)(size); }
void operator delete(void *p) throw() { if (p != 0) (*g_pHelperFuncs->free)(p); }
void operator delete[](void *p) throw() { if (p != 0) (*g_pHelperFuncs->free)(p); }

extern "C" void *memcpy(void *dst, const void *src, size_t n)
{
    uint8 *d = (uint8 *)dst;
    const uint8 *s = (const uint8 *)src;
    while (n-- != 0)
        *d++ = *s++;
    return dst;
}

extern "C" void *memset(void *dst, int value, size_t n)
{
    uint8 *d = (uint8 *)dst;
    while (n-- != 0)
        *d++ = (uint8)value;
    return dst;
}

/* A pure virtual method called during construction or destruction: never happens here; the trap gcc
   requires. */
extern "C" void __cxa_pure_virtual() { for (;;) { } }

namespace Math {

union DoubleWords { double d; struct { uint32 low; uint32 high; } w; };   /* little-endian ARM */
union FloatBits { float f; uint32 bits; };

double fromWords(uint32 high, uint32 low) { DoubleWords u; u.w.high = high; u.w.low = low; return u.d; }
uint32 highWord(double x) { DoubleWords u; u.d = x; return u.w.high; }
uint32 lowWord(double x) { DoubleWords u; u.d = x; return u.w.low; }
float fabsf(float x) { FloatBits u; u.f = x; u.bits &= 0x7fffffff; return u.f; }
float floatFromBits(uint32 bits) { FloatBits u; u.bits = bits; return u.f; }
uint32 floatBits(float x) { FloatBits u; u.f = x; return u.bits; }

/* sqrt(x), bit by bit (fdlibm e_sqrt.c, Sun Microsystems, 1993; public, "Permission to use, copy, modify,
   and distribute this software is freely granted, provided that this notice is preserved").
   Rounds to nearest: the original's inexact-flag trick (one - tiny) amounts to q1 += q1 & 1. */
double ieeeSqrt(double x)
{
    const uint32 sign = 0x80000000u;
    int32 ix0 = (int32)highWord(x), s0, q, m, t, i;
    uint32 ix1 = lowWord(x), r, t1, s1, q1;

    if ((ix0 & 0x7ff00000) == 0x7ff00000)          /* Inf and NaN: sqrt(NaN) = NaN, sqrt(+Inf) = +Inf, sqrt(-Inf) = NaN */
        return x * x + x;
    if (ix0 <= 0) {
        if (((ix0 & ~(int32)sign) | (int32)ix1) == 0) return x;   /* sqrt(+-0) = +-0 */
        if (ix0 < 0) return (x - x) / (x - x);                  /* sqrt(negative) = NaN */
    }
    m = ix0 >> 20;
    if (m == 0) {                                   /* subnormal x */
        while (ix0 == 0) { m -= 21; ix0 |= (int32)(ix1 >> 11); ix1 <<= 21; }
        for (i = 0; (ix0 & 0x00100000) == 0; i++) ix0 <<= 1;
        m -= i - 1; ix0 |= (int32)(ix1 >> (32 - i)); ix1 <<= i;
    }
    m -= 1023;
    ix0 = (ix0 & 0x000fffff) | 0x00100000;
    if (m & 1) { ix0 += ix0 + (int32)((ix1 & sign) >> 31); ix1 += ix1; }   /* odd m: double x to make it even */
    m >>= 1;
    ix0 += ix0 + (int32)((ix1 & sign) >> 31); ix1 += ix1;
    q = s0 = 0; q1 = s1 = 0;
    r = 0x00200000;
    while (r != 0) {
        t = s0 + (int32)r;
        if (t <= ix0) { s0 = t + (int32)r; ix0 -= t; q += (int32)r; }
        ix0 += ix0 + (int32)((ix1 & sign) >> 31); ix1 += ix1; r >>= 1;
    }
    r = sign;
    while (r != 0) {
        t1 = s1 + r;
        t = s0;
        if (t < ix0 || (t == ix0 && t1 <= ix1)) {
            s1 = t1 + r;
            if ((t1 & sign) == sign && (s1 & sign) == 0) s0 += 1;
            ix0 -= t;
            if (ix1 < t1) ix0 -= 1;
            ix1 -= t1;
            q1 += r;
        }
        ix0 += ix0 + (int32)((ix1 & sign) >> 31); ix1 += ix1; r >>= 1;
    }
    if ((ix0 | (int32)ix1) != 0) {                  /* inexact: round to nearest even */
        if (q1 == 0xffffffffu) { q1 = 0; q += 1; }
        else q1 += q1 & 1;
    }
    ix0 = (q >> 1) + 0x3fe00000;
    ix1 = q1 >> 1;
    if ((q & 1) == 1) ix1 |= sign;
    ix0 += m << 20;
    return fromWords((uint32)ix0, ix1);
}

/* fmod(x, y) (fdlibm e_fmod.c, Sun Microsystems, 1993): x - n * y, n = trunc(x / y), exact. */
double fmod(double x, double y)
{
    static const double Zero[2] = { 0.0, -0.0 };
    int32 n, hx, hy, hz, ix, iy, sx, i;
    uint32 lx, ly, lz;

    hx = (int32)highWord(x); lx = lowWord(x);
    hy = (int32)highWord(y); ly = lowWord(y);
    sx = hx & (int32)0x80000000; hx ^= sx; hy &= 0x7fffffff;
    if ((hy | (int32)ly) == 0 || hx >= 0x7ff00000 || (hy | (int32)((ly | (0u - ly)) >> 31)) > 0x7ff00000)   /* y = 0, x not finite, y NaN */
        return (x * y) / (x * y);
    if (hx <= hy) {
        if (hx < hy || lx < ly) return x;           /* |x| < |y|: x */
        if (lx == ly) return Zero[(uint32)sx >> 31]; /* |x| = |y|: +-0 */
    }
    if (hx < 0x00100000) {                          /* ix = ilogb(x) */
        if (hx == 0) { for (ix = -1043, i = (int32)lx; i > 0; i <<= 1) ix -= 1; }
        else { for (ix = -1022, i = hx << 11; i > 0; i <<= 1) ix -= 1; }
    }
    else ix = (hx >> 20) - 1023;
    if (hy < 0x00100000) {                          /* iy = ilogb(y) */
        if (hy == 0) { for (iy = -1043, i = (int32)ly; i > 0; i <<= 1) iy -= 1; }
        else { for (iy = -1022, i = hy << 11; i > 0; i <<= 1) iy -= 1; }
    }
    else iy = (hy >> 20) - 1023;
    if (ix >= -1022) hx = 0x00100000 | (0x000fffff & hx);
    else {                                          /* subnormal x: shift it to normal */
        n = -1022 - ix;
        if (n <= 31) { hx = (hx << n) | (int32)(lx >> (32 - n)); lx <<= n; }
        else { hx = (int32)(lx << (n - 32)); lx = 0; }
    }
    if (iy >= -1022) hy = 0x00100000 | (0x000fffff & hy);
    else {
        n = -1022 - iy;
        if (n <= 31) { hy = (hy << n) | (int32)(ly >> (32 - n)); ly <<= n; }
        else { hy = (int32)(ly << (n - 32)); ly = 0; }
    }
    n = ix - iy;                                    /* fixed-point fmod */
    while (n-- != 0) {
        hz = hx - hy; lz = lx - ly; if (lx < ly) hz -= 1;
        if (hz < 0) { hx = hx + hx + (int32)(lx >> 31); lx = lx + lx; }
        else {
            if ((hz | (int32)lz) == 0) return Zero[(uint32)sx >> 31];
            hx = hz + hz + (int32)(lz >> 31); lx = lz + lz;
        }
    }
    hz = hx - hy; lz = lx - ly; if (lx < ly) hz -= 1;
    if (hz >= 0) { hx = hz; lx = lz; }
    if ((hx | (int32)lx) == 0) return Zero[(uint32)sx >> 31];
    while (hx < 0x00100000) { hx = hx + hx + (int32)(lx >> 31); lx = lx + lx; iy -= 1; }
    if (iy >= -1022) {
        hx = (hx - 0x00100000) | ((iy + 1023) << 20);
        return fromWords((uint32)(hx | sx), lx);
    }
    n = -1022 - iy;                                 /* a subnormal result */
    if (n <= 20) { lx = (lx >> n) | ((uint32)hx << (32 - n)); hx >>= n; }
    else if (n <= 31) { lx = (uint32)(hx << (32 - n)) | (lx >> n); hx = sx; }
    else { lx = (uint32)hx >> (n - 32); hx = sx; }
    return fromWords((uint32)(hx | sx), lx);
}

/* remainder(x, p) (fdlibm e_remainder.c, Sun Microsystems, 1993): x - n * p, n the integer nearest
   x / p, ties to even; what the original's soft-float library computed (double_remainder,
   0x001259E8) for math_rem_pio2. */
double remainder(double x, double p)
{
    int32 hx = (int32)highWord(x), hp = (int32)highWord(p), sx;
    uint32 lx = lowWord(x), lp = lowWord(p);
    double p_half;

    sx = hx & (int32)0x80000000;
    hp &= 0x7fffffff;
    hx &= 0x7fffffff;
    if ((hp | (int32)lp) == 0) return (x * p) / (x * p);              /* p = 0 */
    if (hx >= 0x7ff00000 || (hp >= 0x7ff00000 && ((hp - 0x7ff00000) | (int32)lp) != 0))   /* x not finite, p NaN */
        return (x * p) / (x * p);
    if (hp <= 0x7fdfffff) x = fmod(x, p + p);      /* now |x| < 2p */
    if (((hx - hp) | (int32)(lx - lp)) == 0) return 0.0 * x;
    x = fromWords(highWord(x) & 0x7fffffff, lowWord(x));   /* |x| */
    p = fromWords((uint32)hp, lp);                           /* |p| */
    if (hp < 0x00200000) {
        if (x + x > p) { x -= p; if (x + x >= p) x -= p; }
    }
    else {
        p_half = 0.5 * p;
        if (x > p_half) { x -= p; if (x >= p_half) x -= p; }
    }
    return fromWords(highWord(x) ^ (uint32)sx, lowWord(x));
}

}
'''

PATCHES = [
    ('kh_mod/app_context.cpp', r're:  union \{\n.*?\n  \} number;\n', '  double number;\n'),
    ('kh_mod/app_context.cpp', '''    number.value = (*g_pHelperFuncs->wstrtofloat)(wide);
    value = (float)number.words;''', '''    number = (*g_pHelperFuncs->wstrtofloat)(wide);
    value = (float)number;'''),
    ('kh_mod/app_context.cpp', '''  if (object == (ISwerveObject *)0x0)
    return this;''', '''  if (object == (ISwerveObject *)0x0)
    return (int32)this;                 /* the original left its context pointer in r0 */'''),
    ('kh_mod/app_context.cpp', '''  if (object == (ISwerveObject *)0x0)
    return this;''', '''  if (object == (ISwerveObject *)0x0)
    return (int32)this;                 /* the original left its context pointer in r0 */'''),
    ('kh_mod/camera.cpp', '*(uint32 *)(this->entity + 0x118)', 'field_118'),
    ('kh_mod/camera.cpp', '*(uint32 *)(this->entity + 0x118)', 'field_118'),
    ('kh_mod/enemy.cpp', 'if (FLOAT_GT(distance,FLOAT_16)) {', 'if (distance > 16.0f) {'),
    ('kh_mod/level_object.cpp', '      result = (LevelObject *)position[1];\n', '      /* the binary leaves position[1]\'s bits in r0 here; game_update discards the result */\n'),
    ('kh_mod/level_object.cpp', '    result = (LevelObject *)position[1];\n', '    /* the binary leaves position[1]\'s bits in r0 here; game_update discards the result */\n'),
    ('kh_mod/enemy.cpp', '    result = (int32)float_compare_greater(distance,FLOAT_16);\n',
     '    result = 0;   /* the original returned distance\'s bits (float_compare_greater\'s r0); enemy_update discards it */\n'),
    ('kh_mod/camera.cpp', '  this->entity[0] = 3;   /* LevelObject.kind */', '  kind = 3;'),
    # the hand-typed raw accesses of the listing
    ('kh_mod/kh_mod.hpp', r're:void \*pGame;(\s+)/\* \+0xa4 GUESS: game state;', r'Game *pGame;\1/* +0xa4 the game;'),
    ('kh_mod/script_command.cpp', '  uint8 *hud;', '  Hud *hud;'),
    ('kh_mod/script_command.cpp', 'hud = (uint8 *)app->hud;', 'hud = app->hud;'),
    ('kh_mod/script_command.cpp', r're:hud (!=|==) \(uint8 \*\)0x0', r'hud \1 0'),
    ('kh_mod/script_command.cpp', r're:\(\(Hud \*\)hud\)->', 'hud->'),
    ('kh_mod/script_command.cpp', '*(int32 *)(hud + 0x60) != 0', 'hud->texts[2] != 0'),
    ('kh_mod/script_command.cpp', '*(int32 *)(hud + 0x74) != 0', 'hud->scrolling[2] != 0'),
    ('kh_mod/script_command.cpp', '*(int32 *)(hud + 0x74) = 0;', 'hud->scrolling[2] = 0;'),
    ('kh_mod/script_command.cpp', '*(int32 *)(hud + 0x88) = 1;', 'hud->leaving[2] = 1;'),
    ('kh_mod/script_command.cpp', '*(int32 *)(hud + 0x5c) != 0', 'hud->texts[1] != 0'),
    ('kh_mod/script_command.cpp', '*(int32 *)(hud + 0x70) != 0', 'hud->scrolling[1] != 0'),
    ('kh_mod/script_command.cpp', '*(int32 *)(hud + 0x70) = 0;', 'hud->scrolling[1] = 0;'),
    ('kh_mod/script_command.cpp', '*(int32 *)(hud + 0x84) = 1;', 'hud->leaving[1] = 1;'),
    ('kh_mod/brew_glue.cpp', '  uint32 key = (uint32)wParam;\n  uint32 settings;', '  uint32 key = (uint32)wParam;\n  Progress *settings;'),
    ('kh_mod/brew_glue.cpp', '(*(Character **)((int32)pGame + 0x1f8))->onKeyRelease(key);', '((Game *)pGame)->character->onKeyRelease(key);'),
    ('kh_mod/brew_glue.cpp', 'settings = *(uint32 *)(*(int32 *)(*(int32 *)((int32)pGame + 0x1f0) + 0x84) + 0xa8);',
     'settings = ((Game *)pGame)->camera->app->progress;'),
    ('kh_mod/brew_glue.cpp', 'if (*(uint32 *)(settings + 0x5cc) == key || key == INTEGER_57393 || *(uint32 *)(settings + 0x5d0) == key ||',
     'if ((uint32)settings->controls[0] == key || key == INTEGER_57393 || (uint32)settings->controls[1] == key ||'),
    ('kh_mod/brew_glue.cpp', '    *(uint32 *)(*(int32 *)((int32)pGame + 0x1f0) + 0x200) = 0;', '    ((Game *)pGame)->camera->recenterHeld = 0;'),
    ('kh_mod/boss_combat_region.cpp', '*(int32 *)(*(int32 *)((int32)app->pGame + 0x1f8) + 0x20c)', 'app->pGame->character->targets[0]'),
    ('kh_mod/hud.cpp', '(((*(uint32 *)((int32)app->pGame + 0x210)) == 0))', 'app->pGame->fadeAlpha == 0'),
    ('kh_mod/screen_stack.cpp', '  int32 *screen = (int32 *)topScreen();\n  int32 wasCurrent;', '  Screen *screen = (Screen *)topScreen();\n  int32 wasCurrent;'),
    ('kh_mod/screen_stack.cpp', '    wasCurrent = (int32 *)app->hud == screen;', '    wasCurrent = app->hud == screen;'),
    ('kh_mod/screen_stack.cpp', '    if (screen[0xf] == SCREEN_PICTURE)   /* Screen.kind */', '    if (screen->kind == SCREEN_PICTURE)'),
    ('kh_mod/screen_stack.cpp', r're:    delete \(UIElement \*\)screen; +/\* destroy: vtable slot 0 \*/\n    if \(wasCurrent\)\n      app->hud = \(Hud \*\)0x0;\n    screen = \(int32 \*\)topScreen\(\);',
     '    delete screen;\n    if (wasCurrent)\n      app->hud = 0;\n    screen = (Screen *)topScreen();'),
    ('kh_mod/screen_stack.cpp', '      if ((int32 *)app->hud == screen)\n        app->context->stopMusic();\n      ((UIElement *)screen)->resume();   /* resume: vtable +0x20 */\n      if (redraw)\n        ((UIElement *)screen)->render();',
     '      if (app->hud == screen)\n        app->context->stopMusic();\n      screen->resume();\n      if (redraw)\n        screen->render();'),
    ('kh_mod/screen_stack.cpp', '  if ((uint32)app->hud == (uint32)topScreen())\n    app->resume();', '  if (app->hud == (Screen *)topScreen())\n    app->resume();'),
    ('kh_mod/script_command.cpp', r're:\*\(hud \+ 0x48\)', 'hud->showMagicPoints'),
    ('kh_mod/script_command.cpp', r're:\*\(hud \+ 0x49\)', 'hud->showPlayerGauge'),
    ('kh_mod/script_command.cpp', r're:\*\(hud \+ 0x4a\)', 'hud->showTargetGauge'),
    ('kh_mod/brew_glue.cpp', r're:pGame = \(void \*\)0x0;', 'pGame = 0;'),
    ('kh_mod/kh_app.cpp', r're:pGame = \(void \*\)0x0;', 'pGame = 0;'),
    ('kh_mod/enemy.cpp', 'FLOAT_800 - 0x01140000)', '180.0f)'),
    ('kh_mod/enemy.cpp', 'uint64 Enemy::roam(int32 now, float walkRange)\n{\n', 'void Enemy::roam(int32 now, float walkRange)\n{\n'),
    ('kh_mod/kh_mod.hpp', 'uint64 roam(int32 now, float walkRange);', 'void roam(int32 now, float walkRange);'),
    ('kh_mod/enemy.cpp', """  uint64 result;
  float distance;
  float dx;""", """  float distance;
  float dx;"""),
    ('kh_mod/enemy.cpp', """  float duration;
  float elapsed;
  float x;""", """  float duration;
  int32 elapsed;
  float elapsedF;
  float x;"""),
    ('kh_mod/enemy.cpp', """  MAKE_WORDS(result,(uint32)now,(uint32)this);
""", ''),
    ('kh_mod/enemy.cpp', """      field_84 = INTEGER_3003;
    }
    return result;""", """      field_84 = INTEGER_3003;
    }
    return;"""),
    ('kh_mod/enemy.cpp', """    walkDistance = distance;
    return result;
  }
  if (field_84 != 3003)
    return result;""", """    walkDistance = distance;
    return;
  }
  if (field_84 != 3003)
    return;"""),
    ('kh_mod/enemy.cpp', """  MAKE_WORDS(result,playerPoint[1],playerPoint[0]);   /* the next call's stack arguments, */
  distance = planarDistanceSquared2(position[0], position[1], /* over r0 and r1 */
                                       position[2], playerPoint[0], playerPoint[1]);""",
     """  distance = planarDistanceSquared2(position[0], position[1], position[2], playerPoint[0], playerPoint[1]);"""),
    ('kh_mod/enemy.cpp', """  if (fitWalk() == 0)
    return result;""", """  if (fitWalk() == 0)
    return;"""),
    ('kh_mod/enemy.cpp', """  result.low = walk[1];             /* the next call's fifth argument, over the saved r0 */
  turn = app->context->directionTo(0, 0, walk[0], walk[1]);""", """  turn = app->context->directionTo(0, 0, walk[0], walk[1]);"""),
    ('kh_mod/enemy.cpp', """  field_84 = INTEGER_3002;
  return result;
}""", """  field_84 = INTEGER_3002;
}"""),
    ('kh_mod/enemy.cpp', """      return (int32)enemy->roam(now, enemy->walkRange).low;""",
     """      { enemy->roam(now, enemy->walkRange); return 0; }   /* the original returned a register leftover; enemy_update discards it */"""),
    ('kh_mod/enemy.cpp', """      elapsed = (uint32)(now - walkStartTime);
      if ((int32)elapsed < walkDuration) {
        z = walkStart[2];
        elapsed = (float)((int32)elapsed);
        y = ((elapsed * walk[1]) + walkStart[1]);
        x = ((elapsed * walk[0]) + walkStart[0]);""", """      elapsed = now - walkStartTime;
      if (elapsed < walkDuration) {
        z = walkStart[2];
        elapsedF = (float)elapsed;
        y = ((elapsedF * walk[1]) + walkStart[1]);
        x = ((elapsedF * walk[0]) + walkStart[0]);"""),
    ('kh_mod/screen_stack.cpp', r're:\(\(UIElement \*\)screen\)->resume\(\)', '((Screen *)screen)->resume()'),
    ('kh_mod/enemy.cpp', """  return (int32)enemy->roam(now, FLOAT_9).low;""",
     """  enemy->roam(now, FLOAT_9);
  return 0;                             /* the original returned a register leftover; enemy_update discards it */"""),
]
def apply_patches():
    for fn, old, new in PATCHES:
        p = os.path.join(OUT, fn); t = open(p, encoding='utf-8').read()
        if old.startswith('re:'):
            t2 = re.sub(old[3:], new, t, flags=re.S)
            if t2 == t: warn('patch not applied', fn, old[:50].replace('\n', ' ')); continue
            open(p, 'w', encoding='utf-8', newline='\n').write(t2); continue
        if old not in t: warn('patch not applied', fn, old[:50].replace('\n', ' ')); continue
        open(p, 'w', encoding='utf-8', newline='\n').write(t.replace(old, new, 1))

if __name__ == '__main__':
    wr('kh_mod/kh_mod.hpp', emit_header())
    for fn, funcs in FILES.items(): wr('kh_mod/%s.cpp' % fn, emit_source(fn, funcs))
    apply_patches()
    wr('kh_mod/NAMES.md', emit_names())
    wr('kh_mod/layout_check.cpp', emit_layout_check())
    wr('kh_mod/kh_data.hpp', emit_data())
    wr('brew/brew.hpp', emit_brew())
    wr('brew/swerve.hpp', emit_swerve())
    wr('rt/rt.hpp', RT_HPP)
    wr('rt/rt.cpp', RT_CPP)
    import json
    json.dump({n: dict(cpp=('Math::' + MATH_NAMES[n]) if f.kind == 'math' else cpp_name(f), kind=f.kind, cls=f.cls, addr=f.addr, method=f.method,
                       self_index=f.self_index) for n, f in FUNCS.items()}, open(os.path.join(OUT, 'kh_mod', 'names.json'), 'w'), indent=1)
    print('functions:', collections.Counter(f.kind for f in FUNCS.values()))
    print('float entities:', collections.Counter(v for v in ENT.values()))
    print('files:', {k: len(v) for k, v in FILES.items()})
    for w in WARN: print('WARN', w)
    for s in SUSPECT: print('SUSPECT', s)
