NOBJ = 8
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
VTB = 0x400 + NOBJ * NATSZ + 0xc00 + 0x1000
SW = (1, VTB + 0x400)
FUNCS = [('game_create', 0x0010a5d8, [[at(0), at(0), 0], [at(6, 0x400)], [at(6, 0x500)]])]
VTABLES = {'help': {0xc0: 0, 0x6c: 1}, 'sw': {4: 1, 0x28: 3, 0x8c: 2, 0x94: 2}}
HELPER = 'help'
VRET = {('help', 0xc0): [at(1)]}
VWRITE = {('sw', 0x28): (2, (0,), [at(4), at(5), at(5, 0x40), at(4), 0, at(5, 0x80), at(5)])}
CHOICEN = {1: {0xa8: [at(2)]}, 3: {0: [SW]}, 4: {0: [SW]}, 5: {0: [SW], 0x40: [SW], 0x80: [SW]}}
for i in range(13):
    CHOICEN.setdefault(7, {})[4 * i] = [0, 0x12345678, 0x87654321]
STUBRET = {'helper_malloc_2': [at(0), at(0), 0], 'm3g_load_world': [at(3), at(3), at(3), 0],
           'app_context_add_object': [at(6), at(6, 0x10), at(6, 0x20), 0, at(6, 0x30)],
           'helper_malloc': [at(7)], 'camera_create': [at(6, 0x100)], 'character_create': [at(6, 0x200)],
           'hud_create': [at(6, 0x300)], 'sound_set_create': [at(6, 0x340)]}
DATAPTR = {'STRING_SORA_JUMP_DOT_QCP': 0x001278B8, 'STRING_SORA_HIT_DOT_QCP': 0x001278A8, 'STRING_ENEMY_HIT_DOT_QCP': 0x00127898, 'STRING_SORA_SWIPE_DOT_QCP': 0x00127888, 'STRING_BAD_DOT_MID': 0x00127880, 'STRING_GOOD_DOT_MID': 0x00127874, 'STRING_KEYBLADE_DOT_MID': 0x00127864, 'STRING_EXPLODE_DOT_QCP': 0x00127858, 'STRING_WATER_DOT_QCP': 0x0012784C, 'STRING_THUD_DOT_QCP': 0x00127840, 'STRING_TRANSITION_DOT_QCP': 0x00127830, 'STRING_MAGIC_ALERT_DOT_MID': 0x00127820, 'STRING_MAGIC_CAST_DOT_QCP': 0x00127810, 'STRING_BASE_DOT_M3G': 0x001277D0, 'STRING_CHARACTER_GRP_001277DC': 0x001277DC, 'STRING_GENERAL_SCRIPTS': 0x001277EC, 'STRING_CAMERA': 0x001277FC, 'STRING_CHARACTER': 0x00127804}
RIRAND = 1
