NOBJ = 5
NATSZ = 0x800
def at(k, off=0): return (1, 0x400 + 0x800 * k + off)
NOW = [1000]
FUNCS = [('enemy_hopper_turn', 0x0011D28C, [[at(0)], NOW]),
         ('enemy_turn', 0x0011D3EC, [[at(0)], NOW])]
VTABLES = {'fn': {0: 2}}
VRET = {('fn', 0): [0x19c19c, 0]}
D = [0x41000000, 0x41800000, 0x42000000, 0x40000000, 0x40800000, 0x3f800000]
CHOICEN = {0: {0x88: [2000, 2001, 2002, 2003, 2004, 2005, 2006, 2007, 2008, 2009, 2010, 0],
               0x130: [0, 1], 0x120: [0, 1], 0x12c: [-5, 0, 1], 0x274: [4000, 1000], 0x94: [2005, 2006, 2007],
               0xcc: [900, 1000, 1100], 0x108: [0, 1], 0xf4: [-6, -5, -4, -1, 0, 1, 2, 3, 4, 5, 6, 7, 9],
               0x19c: [(3, 0)], 0x74: [at(1)], 0x40: [at(4)], 0x78: [0x7878], 0x7c: [0x7c7c], 0x114: [0x1414],
               0x3c: [0x3c3c], 0x4: D, 0x8: D, 0xc: D, 0x10: D, 0x14: D},
           1: {0xa8: [at(2)], 0xd4: [at(3)]}, 3: {0x48: [0x11223344]}, 2: {0x5a8: [0, 1]}, 4: {0x118: [0x118118]}}
STUBRET = {'enemy_wait': [0, 1, 7], 'enemy_hurt_step': [0, 1], 'enemy_near_attack': [0, 1],
           'enemy_close_in': [0, 1], 'enemy_leap_attack': [0, 1], 'enemy_swing_attack': [0, 3],
           'enemy_lunge_attack': [0, 1], 'enemy_attack': [0, 1], 'planar_distance_squared_2': D,
           'float_compare_greater': [0x55, 0x66], 'float_to_int': [12, 34], 'enemy_roam': [5, 0x900000007]}
RIRAND = 1
