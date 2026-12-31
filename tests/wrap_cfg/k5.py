NOBJ = 8
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FL = [0, 0x3f800000, 0x40a00000]
FUNCS = [('hud_show_scrolling_text', 0x00105538, [[at(0)], [at(7)], [0, 1, 2, 3, 4]]),
         ('animations_animate', 0x00113340, [[at(1)]]),
         ('user_parameter_get_text', 0x0011448c, [[0, 5, at(6)], [(0, 0), at(3)], [7, 0x123], [at(5, 0x100)]]),
         ('user_parameter_get_text_2', 0x00114520, [[0, 5, at(6)], [(0, 0), at(3)], [7, 0x123], [at(5, 0x100)]])]
VTABLES = {'obj': {0x24: 3, 0x30: 5}, 'help': {0x68: 1}}
HELPER = 'help'
VTFIX = {0: 'obj'}
CHOICEN = {0: {0x44: [at(2)], 0x58: [at(4)], 0x5c: [at(4, 0x80)], 0x60: [at(4)], 0x64: [at(4, 0x80)], 0x68: [at(4)]},
           1: {0x4: [0, at(3)]},
           2: {0x24: [0x12340000 | 176, 240]},
           4: {0x8: [at(6, 0x200)], 0x88: [at(6, 0x200)]},
           6: {0x200: [0x00050001, 0xfff6000a, 0x7fff0003]}}
VWRITE = {('obj', 0x30): (4, (0,), [0, 5, 0xffffffff, 1, 7])}
RETSK = [(0, v) for v in FL] + [at(7, 0x100), (0, 2)]
RIRAND = 1
VDUMP = {('obj', 0x24): {2: 1}}
