NOBJ = 6
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
P = [at(0)]
FUNCS = [('progress_save', 0x0011e6b8, [P, [0, at(3, 0x10)]]),
         ('records_save', 0x0011ea18, [P]),
         ('settings_save', 0x0011ead4, [P, [at(3, 0x10)]])]
VTABLES = {'help': {0: 3, 0x68: 1, 0x6c: 1}}
HELPER = 'help'
CHOICEN = {0: {0x724: [at(1)], 0x728: [0, at(2)]}}
for i in range(100):
    CHOICEN[0][0x384 + 4 * i] = [0, 0, at(3, 0x40)]
VRET = {('help', 0x68): [at(4), at(5)]}
STUBRET = {'progress_write_file': [0, 1, 7]}
STUBWRITE = {'save_write_int': [(3, [3, 9, 0x40])], 'save_write_byte': [(3, [1, 2])],
             'save_write_float': [(3, [5])], 'save_write_string': [(3, [0x11, 0x7ff])]}
RETSK = [(0, 0), (0, 1)]
RIRAND = 1
DATAPTR = {'STRING_SCOREDATA_DOT_DAT': 0x001278C8}
for o in range(0, 0x64, 4):
    CHOICEN[0][o] = [0, 0x01000100, 0x31003000, 0x00000005]
