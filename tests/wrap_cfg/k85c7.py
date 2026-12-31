exec(open(__import__('os').path.join(CFGDIR, 'k85.py'), encoding='utf-8').read())
CHOICEN[6][0] = [0x50]; VRET[('help', 0x10)] = [1] * 6 + [0]; STUBRET['progress_find_variable'] = [at(3, 0x700)]
