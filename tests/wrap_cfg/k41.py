NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('hitsphere_reset', 0x00114c00, [[at(0)]])]
VTABLES = {'help': {0x6c: 1}}
HELPER = 'help'
CHOICEN = {0: {4: [at(1)], 0x20: [at(2)], 0x48: [0, 1, 0], 0x84: [0, 5, 7]}}
STUBRET = {'animations_find': [-1, 3, 5, -1, 0], 'node_has_tag': [0, 1, 1, 0, 0, 1, 0],
           'game_find_object': [0, at(3)], 'string_hash': [0x1234], 'boss_combat_region_pick_marker': [2, 9]}
STUBWRITE = {'user_parameter_get_text_2': [(3, [0, at(3, 0x40), at(3, 0x80)])]}
DATAPTR = {'STRING_NOBALLSONHIT': 0x00126E3C, 'STRING_NOBALLSONMAGIC': 0x00126E4C, 'STRING_SWITCHTARGETS': 0x00126E5C,
           'STRING_DOMAGICHITBOSS': 0x00126E6C, 'STRING_DOHITBOSS': 0x00126E7C, 'STRING_ROTTOCHARACTER': 0x00126E88}
RIRAND = 1
