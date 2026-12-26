#!/usr/bin/env python3
"""Tests de la VM.

  vmtest.py CCPC_EXE [nom...]

1. noyau : le moteur exact et le bytecode donnent la meme trace que le vrai
   noyau, evenement par evenement (tests/traces) ;
2. effets : le bytecode, sans trace de lignes, ecrit les memes variables et
   lance les memes commandes que le moteur exact ;
3. calcul : idem sur 4 000 expressions et valeurs tirees au hasard.
"""
import os
import random
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
# trace : (dossier des scripts CCPC\TESTS\RUN, script principal, coupee)
# coupee : le noyau s'est arrete ou le delai est passe ; on compare le debut
TRACES = {
    'demarrage': ('phase0', None, False),
    'sondes_3': ('phase0', 'SONDES', False),
    'lignes_1': ('phase0', 'F2', False),
    'pile_si': ('phase0', 'SONDES_P', True),
}
for _n in sorted(os.listdir(os.path.join(HERE, 'traces'))):
    if _n.startswith('vm_'):
        TRACES[_n[:-6]] = ('phase2', _n[3:-6].upper(), True)
SEEDS = range(int(os.environ.get("SEED", 0)), int(os.environ.get("SEED", 0)) + 8)
NOISE = re.compile(rb'^[CV]\t.*_EXE_(DATE|TID|PID)_')


def run(*args):
    p = subprocess.run([CCPC, 'run', '-q', *args], capture_output=True, timeout=60)
    if p.returncode:
        raise RuntimeError('%s : code %d %s' % (args, p.returncode, p.stderr.decode('latin1')))
    return p.stdout


def events(data):
    out = []
    for x in data.replace(b'\r\n', b'\n').split(b'\n'):
        # L'horloge et les numeros de TID changent a chaque execution
        if not x or x[:1] == b'#' or NOISE.match(x):
            continue
        x = re.sub(rb'^(L\t[^\t]*\t\d+\t)(##FONCTION=:.*?:=##)?(\\t| )*', rb'\1', x)
        x = re.sub(rb'\)->\d+', b')->TID', x)
        x = re.sub(rb'^(V\t\d\t(?:T\d|_T|TPS_\w*)\t).*', rb'\1', x)
        x = re.sub(rb'^(C\t.*\bT\d = )[\d.]+$', rb'\1', x)
        out.append(x.rstrip(b'\t'))
    return out


def check_kernel(name):
    folder, main, partial = TRACES[name]
    with open(os.path.join(HERE, 'traces', name + '.trace'), 'rb') as f:
        want = events(f.read())
    msgs = []
    args = ['--root', os.path.join(HERE, 'scripts'),
            '--map', 'CCPC\\TESTS\\RUN\\=' + os.path.join(HERE, folder),
            '--map', 'CCPC\\TESTS\\PHASE0\\=' + os.path.join(HERE, 'phase0'), '--trace', '-',
            '-D', 'CPC.VER.MAJ=2.1', '-D', 'CPC.VER.MIN=beta 1.7', '-D', 'CPC.VER.BUILD=2026040121',
            '-D', 'CPC.VER.DATE=01-04-2026[FR/EN]']
    args.append('CCPC\\TESTS\\RUN\\%s.CPC' % main if main else 'KRNL\\KRNL.CPC')
    if main:            # evenements du lancement, dans KRNL.CPC
        while want and not (want[0].startswith(b'C\texe/') and main.encode() in want[0].upper()):
            want.pop(0)
        while want and want[-1].startswith((b'L\tKRNL\\KRNL.CPC', b'C\tccp/')):
            want.pop()
    else:
        while want and not want[0].startswith(b'L'):
            want.pop(0)
    for extra in ([], ['--exact']):
        got = events(run(*extra, *args))
        if not main:
            while got and got[0] != want[0]:
                got.pop(0)
        n = min(len(got), len(want)) if partial else max(len(got), len(want))
        for i in range(n):
            a = want[i] if i < len(want) else b'<fin>'
            b = got[i] if i < len(got) else b'<fin>'
            if a != b:
                msgs.append('%s%s evenement %d\n   avant  %r\n   noyau  %r\n   ccpvm  %r' %
                            (name, ' --exact' if extra else '', i, want[i - 1] if i else b'', a, b))
                break
        if partial and len(got) < len(want):
            msgs.append('%s : ccpvm s\'arrete avant le noyau (%d < %d)' % (name, len(got), len(want)))
    return 'noyau   %-10s %5d evenements' % (name, len(want)), msgs


def effects(args, name):
    try:
        run('--exact', *args)
    except RuntimeError as e:
        # Script qui s'emballe (chaine doublee en boucle) : arret des deux cotes
        try:
            run(*args)
        except RuntimeError:
            return 0, None
        return 0, str(e)
    a = [x for x in run('--exact', '--effects', '-', *args).split(b'\n') if b'\t_EXE_' not in x]
    b = [x for x in run('--effects', '-', *args).split(b'\n') if b'\t_EXE_' not in x]
    drop = re.compile(rb'^(V\t\d\t(?:T\d|_T|TPS_\w*)\t).*')
    a, b = [drop.sub(rb'\1', x) for x in a], [drop.sub(rb'\1', x) for x in b]
    if a == b:
        return len(a), None
    i = next((k for k, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
    return len(a), '%s effet %d\n   avant    %r\n   exact    %r\n   bytecode %r' % (
        name, i, a[i - 1:i], a[i:i + 1], b[i:i + 1])


def check_effects(folder, script):
    root = os.path.join(HERE, 'scripts')
    n, err = effects(['--root', root, '--map', 'CCPC\\TESTS\\RUN\\=' + os.path.join(HERE, folder),
                      '--map', 'CCPC\\TESTS\\PHASE0\\=' + os.path.join(HERE, 'phase0'),
                      'CCPC\\TESTS\\RUN\\' + script], script)
    return n, err


# --- Programmes aleatoires -------------------------------------------------------

VALUES = ['1', '0', '10', '9', '-3', 'abc', '', 'a b', '%A%', '%', 'z" == "z', 'then: txt/ X', 'x else: y', '\\#NULL',
          '/C(1+2)', '/F:f(1)', 'C(2)', '/', '\\', ' x', 'x ', '==', 'N', 'A:B', '100% de', '\\#NO-VAR', 'KRNL\\a.cpc',
          '%B%%C%', 'oui', '3.5', "' x", 'REM/ x', '##', 'T[1]', '//', '%PASLA%', '9999999999', 'fix/ A = piege']
NAMES = ['A', 'B', 'C', 'D', 'T[1]', 'T[2]', 'T[A]', 'T[%A%]', 'a.b']


def program(r):
    def text(depth=2):
        k = r.random()
        if k < .3:
            return '%' + r.choice(NAMES[:6]) + '%'
        if k < .75 or not depth:
            return r.choice(VALUES if r.random() < .25 else ['1', '2', 'abc', 'x y', '10', '.', '/', '\\'])
        return text(depth - 1) + r.choice(['', '', ' ', '/', '-']) + text(depth - 1)

    def val():
        k = r.random()
        if k < .15:
            return '/C(%s%s%s)' % (r.choice(['%A%', '%B%', '3']), r.choice(['+', '-', '*', '/', ' + ']),
                                   r.choice(['%C%', '4', '(%D%-1)']))
        if k < .27:
            return text(1) + '/F:' + call()
        return text()

    def call():
        return r.choice(['f(%s)', 'g(%s, %%B%%)', 'h()', 'f(%s, 1)', 'rien(%s)']).replace('%s', text(1)).replace('%%', '%')

    def cond():
        return '"%s"%s"%s"' % (text(1), r.choice([' == ', ' != ', ' < ', ' >= ', ' ~= ', ' !~= ', ' = ', ' N= ', '==']), text(1))

    def gui():
        return r.choice(['window/ ', 'window/ /modif ', 'button/ ', 'textebox/ ', '.title = ', '.px = ', '.handle = ',
                         '@#A .px ']) + r.choice(['"%s"' % text(1), text(1)]) if r.random() < .7 else \
            r.choice(['create/', '@#B create/', '@ creer/', 'end/ window'])

    def simple():
        k = r.random()
        if k < .55:
            return r.choice(['set/ ', 'SET/ ', 'fix/ ']) + r.choice(NAMES) + r.choice([' = ', ' = ', ' = ', '=', ' =']) + val()
        if k < .65:
            return 'set/ ' + r.choice(NAMES[:4]) + r.choice(['++', '--'])
        if k < .7:
            return 'ccp/ /set.level = ' + r.choice('1223')
        if k < .73:
            return '@#' + r.choice('ABCD') + ' txt/ ' + text()
        if k < .75:
            return 'set/ /s ' + r.choice(NAMES[:6])
        if k < .8:
            return '/F:' + call()
        if k < .87:
            return gui()
        return 'txt/ ' + val()

    def block(depth, fn):
        out = []
        for _ in range(r.randint(1, 4)):
            k = r.random()
            if k < .6:
                out.append(simple())
            elif k < .78:
                body = r.choice([simple(), simple(), 'goto/ L%d' % r.randint(1, 3), 'stop/', 'return/ x'])
                out.append('if/ %s then: %s' % (cond(), body) + (' else: ' + simple() if r.random() < .4 else ''))
            elif k < .95 and depth:
                out += ['if/ %s then:' % cond(), *block(depth - 1, fn)]
                if r.random() < .5:
                    out += ['else:', *block(depth - 1, fn)]
                out.append('end/ if')
            elif fn and k < .98:
                out.append('return/ ' + val())
            else:
                out.append(r.choice(["' x", '// y', '', 'txt/', ':L%d:' % r.randint(1, 3), 'zz ' + text()]))
        return out

    init = ['set/ %s = %s' % (n, r.choice(VALUES)) for n in ('A', 'B', 'C', 'D', 'T[1]', 'T[2]')]
    fns = []
    for d in ('f(p)', 'g(p, q)', 'h()'):
        fns += ['function/ ' + d, *[x.replace('%A%', '%p%') for x in block(1, True)], 'end/ function']
    # Compteur : borne les boucles de GOTO/
    guard = ['set/ ZN++', 'if/ "%ZN%" > "40" then: goto/ FINAL']
    main = ['set/ ZN = 0']
    for i in (1, 2, 3):
        main += [':L%d:' % i, *guard, *block(2, False)]
    return '\r\n'.join(init + fns + main + [':FINAL:', 'txt/ fin %A% %B%', 'txt/ fin2', ''])


def check_random(seed, count, folder):
    r = random.Random(seed)
    total, bad = 0, []
    for i in range(count):
        name = 'R%d_%d.CPC' % (seed, i)
        path = os.path.join(folder, name)
        with open(path, 'wb') as f:
            f.write(program(r).encode('latin1'))
        try:
            n, err = effects(['--root', folder, name], name)
        except (RuntimeError, subprocess.TimeoutExpired) as e:
            n, err = 0, '%s : %s' % (name, e)
        total += n
        if err:
            keep = os.path.join(tempfile.gettempdir(), name)
            os.replace(path, keep)
            bad.append(err + '\n   script : ' + keep)
            if len(bad) > 2:
                break
        else:
            os.remove(path)
    return total, bad


def main(names):
    bad = []
    with ThreadPoolExecutor(min(8, os.cpu_count() or 2)) as pool, tempfile.TemporaryDirectory() as tmp:
        jobs = [pool.submit(check_kernel, n) for n in TRACES if not names or n in names]
        eff = [] if names else [pool.submit(check_effects, d, f) for d in ('phase0', 'phase2', 'phase4', 'phase6', 'golden')
                                for f in sorted(os.listdir(os.path.join(HERE, d))) if f.endswith('.CPC')]
        rnd = [] if names else [pool.submit(check_random, s, 100, tmp) for s in SEEDS]
        for j in jobs:
            text, msgs = j.result()
            print(text)
            bad += msgs
        for label, group in (('effets ', eff), ('hasard ', rnd)):
            res = [j.result() for j in group]
            for _, e in res:
                bad += e if isinstance(e, list) else [e] if e else []
            if res:
                print('%s %d lots, %d effets' % (label, len(res), sum(n for n, _ in res)))
    for m in bad:
        print('ECHEC', m)
    print('%d echec(s)' % len(bad))
    return bool(bad)


if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    CCPC = os.path.abspath(sys.argv[1])
    sys.exit(main(sys.argv[2:]))
