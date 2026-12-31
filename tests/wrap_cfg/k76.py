NOBJ = 14
NATSZ = 0x400
def at(k, off=0): return (1, 0x400 + 0x400 * k + off)
FUNCS = [('screen_stack_on_web_event', 0x0010888C,
          [[at(0)], list(range(11)) + [1, 2, 5, 5, 7], [0, 1, 2, 3, 5, 6, 1, 2, 5, 6], [7, 9], [at(8)]])]
CHOICEN = {0: {0: [at(1)], 8: [0x0808], 0x18: [at(7)], 0x60: [0, 1], 0x64: [0, at(9)]},
           1: {0x94: [0x9494], 0xa8: [at(2)], 0xc4: [at(13)]},
           3: {8: [at(6)], 0x3c: [0, 2, 3, 1]}, 4: {8: [at(6)], 0x3c: [0, 2, 3]},
           5: {8: [at(6)]}, 6: {0: [0x00100005, 0xfff00020], 4: [0x00200030]}, 7: {0x48: [3, 1, 4]},
           8: {0: [at(12)], 4: [at(12, 8)], 8: [at(12)], 12: [at(12)], 16: [at(12, 8)], 20: [at(12)]}}
VTABLES = {'help': {0x20: 5, 0x40: 3, 0x6c: 1, 0x90: 1, 0xc8: 3, 0x100: 2}}
HELPER = 'help'
VRET = {('help', 0x100): [at(12, 4), at(12, 12), at(12, 6)], ('help', 0x90): [5, 77]}
STUBRET = {'screen_stack_top': [at(3), at(4)], 'ui_element_find_child': [at(5)],
           'helper_malloc': [at(9), at(10), at(11)], 'text_style_create': [at(11)], 'text_box_create': [at(5)],
           'screen_stack_scale': [3, 20], 'progress_score': [100, 7]}
RIRAND = 1
DATAPTR = {'STRING_SAVEGAME_DOT_DAT_00127CF4': 0x00127CF4, 'STRING_ISLAND': 0x00127CEC, 'STRING_WONDERLAND': 0x00127CE0,
           'STRING_AGRABAH': 0x00127CD8, 'STRING_CASTLE': 0x00127CD0,
           'STRING_PERCENT_S_PERCENT_D_SLASH_PERCENT': 0x00127D04}
