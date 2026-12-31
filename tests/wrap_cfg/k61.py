NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
K = [0xe021, 0xe035, 0xe022, 0xe010, 0xe011, 0xe012]
FUNCS = [('hud_handle_key', 0x00108414, [[at(0)], [0, 1, 0x12345], K]),
         ('app_update', 0x0010ea64, [[at(1)]]),
         ('app_load_level', 0x0010edec, [[at(1)]])]
VTABLES = {'help': {0xb0: 0}}
HELPER = 'help'
VRET = {('help', 0xb0): [0, 100, 300, 0x10000, 0x80000000]}
CHOICEN = {0: {0x44: [at(1)], 0x34: [at(0, 0x700)], 0x700: [0, 0x1234], 0x704: [0, 0x1234], 0x58: [0, 0x4444],
               0x20: [0x2222], 0xd0: [0x11223344]},
           1: {0xcc: [0, 5, 5, 1], 0xd0: [0x3333], 0xa8: [at(2)], 0x90: [0, 0, 0, 1], 0x9c: [at(1)],
               0xa4: [0, at(3)], 0xa0: [0, 0x5555], 0xc4: [0, 0x7777, 0x7777], 0x6c: [0x6666], 0x94: [0x9494],
               0x7c: [0, 5, 0x12345678], 0x80: [0, 50, 0x12345678], 0x84: [0, 1000], 0x88: [7]},
           2: {0x5e8: K, 0x5ec: K, 0x5dc: K, 0x5e0: K}}
STUBRET = {'text_box_scroll_down': [0, 1], 'game_create': [0, at(3), at(3)]}
STUBWRITE = {'intro_update': [(3, [0, 0, 1], 0)], 'game_create': [(2, [0, 0, 0x1f5, 1], 0)],
             'game_setup': [(1, [0, 0, 2], 0)],
             'animations_update': [(0, [0, 0, 0, 1], 0x90)]}
RIRAND = 1
