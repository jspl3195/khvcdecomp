NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB)
FUNCS = [('intro_load_scene', 0x0011b890, [[at(0)], [at(7), at(7, 0x10)]])]
VTABLES = {'sw': {4: 1, 0x28: 3, 0x8c: 2}}
VWRITE = {('sw', 0x28): (2, (0,), [at(4), at(5), 0, at(4), None, at(5), at(4, 0x100)])}
CHOICEN = {0: {4: [at(1)], 0xc: [0, at(4)], 0x9c: [0, 1, 2, 2, 2, 2, 5]},
           1: {0x6c: [0, at(3), at(3)], 0x9c: [at(2)], 0x94: [at(2, 0x100)]},
           3: {0: [SW]}, 4: {0: [SW], 0x100: [SW]}, 5: {0: [SW]}, 6: {0: [SW]},
           7: {0: [0, 0, 0, 7], 0x10: [0, 7]}}
STUBRET = {'m3g_load_world': [0, at(3), at(6), at(6), at(3)], 'app_context_add_object': [0, at(6), at(6, 0x40)]}
DATAPTR = {'STRING_DISNEY_DOT_M3G': 0x0012799C, 'STRING_SWERVE_DOT_M3G': 0x001279A8, 'STRING_INTRO_DOT_M3G': 0x001279B4,
           'STRING_CHARACTER_GRP_001279C0': 0x001279C0}
RIRAND = 1
