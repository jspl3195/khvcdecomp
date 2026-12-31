import re
NOBJ = 15
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
SCR = 0x400 + NOBJ * NATSZ + 0xc00
def vt(j): return (1, SCR + 0x1000 + 0x400 * j)
# the addresses of the data script_command_run uses
DATAPTR = {
    'DATA_AT_0012710C': 0x0012710C,
    'DATA_AT_001276CC': 0x001276CC,
    'DATA_AT_001276EC': 0x001276EC,
    'DATA_AT_001276F4': 0x001276F4,
    'DATA_AT_001276FC': 0x001276FC,
    'STRING_ACTIVATE': 0x00127658,
    'STRING_ALL_00127714': 0x00127714,
    'STRING_ALL_00127728': 0x00127728,
    'STRING_AND_AND': 0x001276D4,
    'STRING_ATTACK': 0x0012736C,
    'STRING_BAR_BAR': 0x001276D0,
    'STRING_BLIZZARD': 0x00127510,
    'STRING_DOT_M3G_0012770C': 0x0012770C,
    'STRING_DROP': 0x001273CC,
    'STRING_ELIXIR': 0x001276C4,
    'STRING_ENEMY': 0x00127718,
    'STRING_ENGINE_VER': 0x001276D8,
    'STRING_EQUALS_001276E8': 0x001276E8,
    'STRING_EQUALS_001276F0': 0x001276F0,
    'STRING_EQUALS_001276F8': 0x001276F8,
    'STRING_EQUALS_EQUALS': 0x001276E4,
    'STRING_ETHER': 0x001276BC,
    'STRING_EXP': 0x001276A4,
    'STRING_FIRE': 0x00127508,
    'STRING_GRAB': 0x00127664,
    'STRING_HEALTH': 0x0012768C,
    'STRING_HIDE': 0x00127730,
    'STRING_HIPOTION': 0x001276B0,
    'STRING_LIFT_001273C4': 0x001273C4,
    'STRING_LOADING_00127738': 0x00127738,
    'STRING_LOADING_00127740': 0x00127740,
    'STRING_LOCK': 0x0012766C,
    'STRING_MAGIC': 0x00127694,
    'STRING_MAIN_MENU': 0x00127634,
    'STRING_MUNNY': 0x0012769C,
    'STRING_OPEN': 0x00127674,
    'STRING_OPTIONS': 0x0012762C,
    'STRING_PLACE': 0x00127684,
    'STRING_POTION': 0x001276A8,
    'STRING_RESTART_GAME': 0x00127640,
    'STRING_SAVE': 0x0012761C,
    'STRING_SHOP': 0x00127624,
    'STRING_SHOW': 0x00127720,
    'STRING_TALK': 0x0012767C,
    'STRING_THUNDER': 0x0012751C,
    'STRING_UNPAUSE': 0x00127650,
}
TYPES = [3, 4, 5, 6, 0xe, 0xf, 0x10, 0x13, 0x14, 0x15, 0x16, 0x17, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x22, 0x23,
         0x24, 0x25, 0x26, 0x27, 0x29, 0x29, 0x29, 0x29, 0x29, 0x2c, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33, 0x35, 0x36,
         0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x41, 0x42, 0x42, 0x43, 0x44, 0x46, 0x47, 0x48, 0x49, 0x4a,
         0x4b, 0x4d, 0x4e, 0x4f, 0x50, 0x50, 0x52, 0x53, 0x54, 0, 1, 0x55]
FL = [0, 0x3f800000, 0xc0000000, 0x42c80000]
TYPES = [3, 4, 5, 0x1c, 0x1e, 0x42, 0x38, 0x49, 0x1b]
FUNCS = [('script_command_run', 0x00110924, [[at(6)]])]
CHOICEN = {0: {0xa4: [at(1)], 0xd4: [0], 0x94: [0x9494], 0x98: [0, 0x9898], 0xa8: [at(3)], 0x9c: [0x9c9c],
               0xbc: [0, 0xbcbc], 0xc0: [0, 0xc0c0], 0x6c: [at(4)], 0xc8: [0, 0xc8c8], 0xd0: [0xd0d0]},
           1: {0x1f8: [at(5)], 0x1f0: [at(10)], 0: [0x1010]},
           2: {0x48: [0x00010101, 0x100, 0x01000001, 0], 0x5c: [0, 1], 0x60: [0, 1], 0x70: [0, 1], 0x74: [0, 1]},
           3: {0x594: [0, 50, 0xffffffff], 0x5bc: [0, 0x5bbc]},
           4: {0: [vt(1)]},
           5: {0x1e4: [0, at(9)], 0x1f0: [0, at(9)], 0x23c: [0, at(11)], 0x240: [0, at(11)],
               0x1c8: [0x11, 0x12, 0, 3], 0x80: FL},
           6: {0: TYPES, 0xc: [0, at(7), at(7), at(7)], 0x10: [0, at(8), at(8)], 0x14: FL, 0x18: FL,
               0x1c: list(range(0, 17)) + [0xffffffff], 0x20: [0, 1, 0xffffffff, 0xfffffffe, 5, 300],
               0x24: [0, 3, 0x30], 0x28: [0, 7], 0x2c: [0x2c2c], 0x30: [0, 1, 2], 0x34: [0, 1, 2], 0x38: [0, 1],
               0x3c: [0, 1], 0x40: [0, 0x4040, 0x4040], 0x44: FL, 0x48: FL, 0x4c: FL},
           7: {0: [4, 5, 0, 2], 8: [at(9)], 0xc: [0x2E6723BD, 0x10C617E4, 5], 0x14: [0, 0x1414], 0x18: [0, 0x1818],
               0x1c: [0, 1], 0x1cc: [0, at(8)]},
           8: {0xc: [0x10C617E4, 1, 0x2E6723BD]},
           9: {0: [vt(1)]}, 12: {0: [vt(1)]}, 13: {0: [vt(1)]}}
VTABLES = {'help': {0xc0: 0, 0x10: 2, 0x6c: 1, 0x68: 1, 0x14: 1, 0x08: 2, 0x0c: 2, 0xfc: 2, 0xf8: 2},
           'sw': {0x4: 1, 0x28: 3, 0x8c: 2, 0xcc: 2, 0xd0: 2, 0xb4: 2, 0xc0: 3, 0xc4: 3, 0x4c: 2}}
HELPER = 'help'
VRET = {('help', 0xc0): [at(0)], ('help', 0x10): [1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0],
        ('help', 0xfc): [0, 0, 1, 0, 0], ('help', 0xf8): [0, 1], ('help', 0x68): [0x6868], ('help', 0x14): [3, 8]}
VWRITE = {('sw', 0x28): [(2, (0,), [at(12), at(12), 0])], ('sw', 0xb4): [(1, (0,), [1, 2, 3, 0, 2])],
          ('sw', 0xc0): [(2, (0,), [at(13), 0, at(13)])], ('sw', 0xcc): [(1, (0,), [at(13), 0])]}
STUBRET = {'string_split': [1, 2, 3, 4, 5, 0, 4], 'helper_malloc': [at(14)], 'progress_find_variable': [0, at(3, 0x700)],
           'm3g_load_last_object': [0, at(12)], 'script_command_find_object': [0, at(7)],
           'progress_get_status': [0, 1, 1], 'string_remove_prefix': [0, 0, 1], 'animations_find': [0xffffffff, 2, 3],
           'float_to_int': [1, 2, 0x30], 'level_object_get_height': FL, 'float_multiply': FL, 'float_add': FL,
           'game_get_surface_height': FL, 'app_context_add_object': [0x7a7a], 'string_to_float': FL}
STUBWRITE = {'text_table_get_wide_text': [(2, [0, 0x7777], 0)], 'string_to_wide': [(2, [0, 0x7878], 0)],
             'user_parameter_get_text_2': [(3, [0, 0x4141], 0)], 'game_get_surface_height': [(5, [0, 1], 0)],
             'level_object_get_position': [(0, FL, 0), (0, FL, 4), (0, FL, 8)]}
RIRAND = 1
