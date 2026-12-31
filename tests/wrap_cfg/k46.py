NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('motion_entity_update', 0x0012312c, [[at(0)], [0, 1000], [0, 16, 33, -5]])]
F = [0, 0x80000000, 0x3f800000, 0xbf800000, 0x3dcccccd, 0xbdcccccd, 0x40000000, 0x7fc00000, 0x3c23d70a]
CHOICEN = {0: {0x12c: [0, at(1)], 0x84: [at(2)], 0x150: [0, 0, 1, 1], 0x1ac: [0, 1, 1], 0x1a0: [-100, -10, 0, 50, 500],
               0x1a4: [-1, 0, 100, 1000], 0x154: [0, 1], 0x18c: [0, 1, 2, 3], 0x190: [0, 1, 2], 0x194: [0, 1, 2],
               0x198: [0, 1, 2], 0x199: [0, 1, 2], 0x19a: [0, 1, 2], 0x19c: [0, at(3)],
               0x1b0: F, 0x1b4: F, 0x1b8: F, 0x1bc: F, 0x1c0: F, 0x1c4: F, 0x1a8: F, 0x70: F}}
STUBRET = {'float_reverse_divide': [0, 0x3f000000, 0x3f800000, 0x40000000, 0x3f7fffff, 0x7fc00000],
           'float_multiply': F, 'float_subtract': F, 'float_add': F,
           'float_to_double': [0, 0x3ff0000000000000, 0x3fe0000000000000, 0x3f847ae147ae147b, 0x3f847ae147ae147a,
                               0x3f50624dd2f1a9fc, 0x4000000000000000, 0x7ff8000000000000]}
RIRAND = 1
