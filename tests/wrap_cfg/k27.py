NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('progress_load', 0x0011b178, [[at(0)], [0, at(2, 0x100)]])]
VTABLES = {'help': {0x68: 1, 0: 3, 0x6c: 1}}
HELPER = 'help'
VRET = {('help', 0x68): [at(3), at(3, 0x10), 0]}
CHOICEN = {0: {0: [0, 5, 0x12345678], 4: [0, 7, 0x87654321], 0x724: [at(1)], 0x728: [0, at(2)]}, 1: {0xc4: [0, at(2, 0x40)], 0xc8: [0, at(2, 0x80)]}}
STUBRET = {'progress_read_file': [1, 0, 1], 'save_read_int': [0, 1, 2, 3, 5, 0x7fffffff & 3, 4, 7],
           'save_read_float': [0x3f800000, 0x40000000], 'save_read_byte': [0x30, 0x31, 0x30, 0x41, 0x130],
           'save_read_string': [0, at(2, 0x200), at(2, 0x300)]}
RIRAND = 1
