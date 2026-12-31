NOBJ = 3
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
B = [0, 1, 2]
FUNCS = [('level_object_load_clipart', 0x0011b044, [[at(0)], B, B, B, B, [at(2)]])]
CHOICEN = {0: {0x84: [at(1)], 0x14: [0x1414], 8: [0x0808], 0x1c: [0x11223344]}, 1: {0x94: [0x9494], 0xa4: [0x4444]},
           2: {0: [0, 5]}}
STUBRET = {'app_context_add_object': [0, 0x5555, 0x6666]}
RIRAND = 1
