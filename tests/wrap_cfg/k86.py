import random as _r
exec(open(__import__('os').path.join(CFGDIR, 'insnlib.py')).read())
NOBJ = 8; NATSZ = 0x1000; RMALIGN = 1
FUNCS = [('engine_memory_set_caching', 0x00100028, [[(1, 0x400)], [0, 1, 1, 1, 2, 2, 2, 3, -1]])]
_g = _r.Random(86)
_desc = [0] + [_g.getrandbits(32) for _ in range(30)]
CHOICEN = {0: {0: [(1, 0x1400)]}, 1: {0: [(1, (0x2400 - 0x1b400) & 0xffffffff)]},
           2: dict((4 * k, _desc if k else _desc[1:]) for k in range(12))}
INSNRET = {'cpsr_read': [0x10, 0x13, 0x1f, 0x60000010, 0x12, 0x80000017, 0x10, 0xd3],
           'cp15_read_translation_base': [(1, 0x4000), (1, 0x4123), (1, 0x7ffc), (1, 0x4abc)],
           'cp15_read_domain_access': [0x55555555, 1, 0, 0xffffffff, 0x12345678],
           'cp15_dcache_test_clean_invalidate': [1, 1, 0, 1, 0, 0, 1]}
INSN = {0x100044: ('cpsr_read', 'r1', None), 0x100050: ('cp15_read_translation_base', 'r1', None),
        0x100058: ('cp15_read_domain_access', 'r2', None), 0x10005c: ('cp15_write_domain_access', None, 3),
        0x100060: ('cp15_dcache_test_clean_invalidate', 'Z', None), 0x1000e4: ('cp15_invalidate_data_tlb', None, 0),
        0x1000f8: ('cp15_write_domain_access', None, 2),
        0x10009c: ('cpsr_read', 'r1', None), 0x1000a8: ('cp15_read_translation_base', 'r1', None),
        0x1000b4: ('cp15_read_domain_access', 'r2', None), 0x1000b8: ('cp15_write_domain_access', None, 3),
        0x1000bc: ('cp15_dcache_test_clean_invalidate', 'Z', None)}
HOSTPRE = hostpre(INSNRET)
RIRAND = 1
