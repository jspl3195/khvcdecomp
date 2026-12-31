# shared by the cp15 configs (k86): host definitions of the common.h instruction helpers (rt/insn.S in the build),
# scripted like the binary's INSN hooks; C linkage, as rt/rt.hpp declares them
SIG = {'cpsr_read': ('uint32', ''), 'cpsr_write_control': ('void', 'uint32 a0'),
       'cp15_read_translation_base': ('uint32', ''), 'cp15_read_domain_access': ('uint32', ''),
       'cp15_write_domain_access': ('void', 'uint32 a0'), 'cp15_dcache_test_clean_invalidate': ('int32', ''),
       'cp15_invalidate_data_tlb': ('void', 'uint32 a0')}
def hostpre(INSNRET):
    out = []
    for n, (ret, p) in SIG.items():
        src = 'lgn += sprintf(lg + lgn, " %s(%s)"%s);' % (n, '%s' if p else '', ', tg(a0)' if p else '')
        body = '  ' + src + '\n'
        if ret != 'void':
            vv = INSNRET[n]
            body += '  { static const uint32 t[] = { %s }, q[] = { %s }; int i = ri++ %% %d; return (%s)(q[i] ? (uint32)Rm + t[i] : t[i]); }\n' % (
                ','.join(str((v[1] if isinstance(v, tuple) else v) & 0xffffffff) + 'u' for v in vv),
                ','.join('1' if isinstance(v, tuple) else '0' for v in vv), len(vv), ret)
        out.append('extern "C" %s %s(%s) {\n%s}\n' % (ret, n, p or 'void', body))
    return ''.join(out)
