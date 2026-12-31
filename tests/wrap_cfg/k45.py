NOBJ = 4
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
FUNCS = [('enemy_attack_step', 0x0011ec28, [[at(0)], [0, 100, 499, 500, 501, 1000]])]
CHOICEN = {0: {0x104: [1, 1, 1, 1, 2, 0], 0x13c: [0x65, 0x65, 0x66, 0x66, 0x67], 0x164: [0, 500, 1000],
               0x74: [at(1)], 0x20: [at(2)], 0x40: [at(3)]}}
STUBRET = {'combat_region_take_attack_token': [0, 1, 1]}
STUBWRITE = {'enemy_get_player_point': [(0, [0x3f800000, 0x40400000], 0), (0, [0x41000000, 0], 4)],
             'level_object_get_position': [(0, [0x3f800000, 0x40800000], 0), (0, [0x42000000, 0], 4)]}
RIRAND = 1
