NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB)
FUNCS = [('camera_destroy', 0x0010c73c, [[at(0)], [0, 1, 7]]),
         ('character_destroy', 0x0010c92c, [[at(1)], [0, 1]])]
VTABLES = {'sw': {4: 1}}
CHOICEN = {0: {0x1c8: [0, at(0, 0x700)], 0x204: [0, at(0, 0x710)], 0x700: [SW], 0x710: [SW]},
           1: {0x1f0: [0, 0x1234], 0x1e0: [0, at(1, 0x700)], 0x1e4: [0, at(1, 0x710)], 0x1e8: [0, at(1, 0x720)],
               0x1ec: [0, at(1, 0x730)], 0x1dc: [0, at(1, 0x740)], 0x700: [SW], 0x710: [SW], 0x720: [SW],
               0x730: [SW], 0x740: [SW], 0x84: [at(2)]},
           2: {0x94: [0x5555], 0xa4: [at(3)]}, 3: {0: [0x7777]}}
RIRAND = 1
