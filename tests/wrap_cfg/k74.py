NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('character_update_animations', 0x0011BB9C, [[at(0)], [at(4)]])]
D = [0, 0x3f800000, 0xbf800000, 0x80000000, 0x7fc00000, 0x3f000000]
ANIM = {0x2b8 + 4 * i: [0x100 + i] for i in range(29)}
C0 = {0x84: [at(1)], 0x8c: [16, 33],
      0x1c8: list(range(0x14)) + [0xc, 0, 2, 3, 4, 5, 6, 0xd, 0xf, 0x13],
      0x1cc: [8, 9, 10, 11, 10, 10], 0x1d4: [8, 9, 10, 11, 0, 10], 0x1d0: [0, 2, 4, 5, 6, 0x11, 0x12, 10, 0],
      0x298: [0, 1], 0x29c: [0, 1, 0], 0x278: [0, 0x100, 0], 0x2a4: [0, 1], 0x2a8: [0, 10, 40, 0xfffffffb, 16],
      0x2ac: [0xffffffff, 0x100, 0x101, 0x102, 0x103, 0x115, 7], 0x2b0: [0x105, 0x106], 0x2b4: [0x105, 0x106],
      0x23c: [0, at(5)], 0x240: [0, at(5)], 0x248: [0, at(5)], 0x68: D, 0x6c: D, 0x70: D}
C0.update(ANIM)
CHOICEN = {0: C0, 1: {0x9c: [0x9c9c], 0xa8: [at(2)], 0xa4: [at(3)]}, 2: {0x514: D}, 3: {0x1f8: [at(0)]},
           4: {0: D, 4: D, 8: D}, 5: {0x110: [0, 1]}}
STUBRET = {'animations_get_state': [4, 2, 4, 4, 1, 2, 4, 0, 4], 'float_subtract': D}
STUBWRITE = {'level_object_get_position': [(0, D, 0), (0, D, 4), (0, D, 8)]}
RIRAND = 1
