NOBJ = 8
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FUNCS = [('motion_entity_reset', 0x0011e07c, [[at(0)]]),
         ('character_reset', 0x0011e0b4, [[at(0)]]),
         ('level_object_set_visible', 0x001201cc, [[at(1)], [0, 1, 5]]),
         ('progress_file_exists', 0x00112a98, [[at(2)], [at(3)], [0, 1, 2]])]
VTABLES = {'obj': {0x8c: 2}, 'help': {0x8: 2, 0xc: 2, 0x14: 1, 0x68: 1, 0x6c: 1}}
HELPER = 'help'
VTFIX = {0: 'obj'}
CHOICEN = {1: {8: [at(4)], 0x10: [0, at(5)], 0x4c: [0, 1], 0x50: [0, 0, 1]},
           2: {0x724: [at(6)]}, 6: {0xa8: [at(7)]}}
RETSK = [(0, 0), at(0), (0, 7)]
RIRAND = 1
VRET = {('help', 0x14): [0, 3, 12], ('help', 0x68): [at(5), 0, at(4)]}
STUBRET = {'progress_read_file': [0, 1, 2, -1]}
DATAPTR = {'STRING_DOT_M3G_00127910': 0x00127910}
