#!/usr/bin/env python3
"""Tests du front-end CCPC.

  run.py CCPC_EXE [--update]

1. golden : l'arbre de chaque tests/golden/*.CPC est identique au .ast voisin ;
2. corpus : tous les scripts de bin/ sont analyses, avec exactement les
   diagnostics de tests/corpus.txt ;
3. traces : pour chaque ligne executee par le vrai noyau, meme texte au meme
   numero de ligne et meme commande reconnue ; aucune ligne ignoree a tort.

--update reecrit les fichiers de reference de 1 et 2 : relire le diff ensuite.
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TRACES = ['sondes_3', 'lignes_1', 'pile_si', 'demarrage']
failures = 0


def fail(msg):
    global failures
    failures += 1
    print('ECHEC', msg)


def ccpc(*args):
    p = subprocess.run([CCPC, *args], capture_output=True, cwd=ROOT, timeout=60)
    if p.returncode not in (0, 1):
        fail('ccpc %s : code %d' % (' '.join(args[-1:]), p.returncode))
    return p.stdout.replace(b'\r\n', b'\n'), p.stderr.replace(b'\r\n', b'\n')


def reference(path, data, update):
    if update:
        with open(path, 'wb') as f:
            f.write(data)
        return
    try:
        with open(path, 'rb') as f:
            want = f.read().replace(b'\r\n', b'\n')
    except FileNotFoundError:
        return fail('reference absente : ' + path)
    if want != data:
        a, b = want.split(b'\n'), data.split(b'\n')
        i = next((k for k, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
        fail('%s ligne %d\n   attendu %r\n   obtenu  %r' % (
            os.path.relpath(path, ROOT), i + 1, a[i:i + 1], b[i:i + 1]))


def script(name):
    name = name.strip().replace('\\', '/').upper()
    m = re.match(r'CCPC/TESTS/(RUN|PHASE0)/(.+)', name)
    return os.path.join(HERE, 'phase0', m.group(2)) if m else os.path.join(HERE, 'scripts', name)


def check_trace(name):
    files, n = {}, 0
    with open(os.path.join(HERE, 'traces', name + '.trace'), 'rb') as f:
        events = [x.rstrip(b'\r').split(b'\t') for x in f.read().split(b'\n') if x]
    for i, e in enumerate(events):
        if e[0] != b'L':
            continue
        path = script(e[1].decode('ascii'))
        # vmtrace.py reecrit la fin de KRNL.CPC a chaque execution : tests/scripts
        # contient la version de la trace de demarrage seulement
        if path.endswith('KRNL.CPC') and name != 'demarrage':
            continue
        if path not in files:
            out, _ = ccpc('-q', '--lines', path)
            files[path] = [x.split(b'\t', 4) for x in out.split(b'\n') if x]
        num = int(e[2])
        text = re.sub(rb'^##FONCTION=:.*?:=##', b'', b'\t'.join(e[3:]))
        where = '%s : %s ligne %d' % (name, os.path.basename(path), num)
        if num > len(files[path]):
            fail(where + ' : au-dela de la fin')
            continue
        _, ignored, en, fr, mine = files[path][num - 1]
        n += 1
        # Le noyau retire les tabulations et espaces de tete en deux passes seulement
        if mine != re.sub(rb'^(\\t| )+', b'', text):
            fail('%s\n   noyau %r\n   ccpc  %r' % (where, text, mine))
        if ignored == b'1' and len(mine) >= 3:
            fail(where + ' : ignoree a tort')
        # Premier evenement C de cette ligne : apres un /F:, c'est l'appel EXE/ interne
        after = events[i + 1] if i + 1 < len(events) else [b'']
        if after[0] == b'C' and b'/F:' not in text.upper():
            if after[1].lower() not in (en.lower(), fr.lower()):
                fail('%s : commande %r, ccpc %r' % (where, after[1], en))
        elif after[0] in (b'L', b'V') and en and b'%' not in text:
            fail('%s : ccpc reconnait %r, pas le noyau' % (where, en))
    print('trace %-10s %4d lignes, %2d fichiers' % (name, n, len(files)))


def main(update):
    gold = os.path.join(HERE, 'golden')
    names = sorted(x for x in os.listdir(gold) if x.upper().endswith('.CPC'))
    for x in names:
        p = os.path.join(gold, x)
        out, err = ccpc('--dump-ast', p)
        err = err.replace(p.encode() + b':', b'')
        reference(p[:-4] + '.ast', out + b'---\n' + err, update)
    print('golden     %d fichiers' % len(names))

    files = []
    for d, _, fs in os.walk(os.path.join(ROOT, 'bin')):
        files += [os.path.relpath(os.path.join(d, f), ROOT).replace('\\', '/')
                  for f in fs if f.lower().endswith('.cpc')]
    files.sort(key=str.lower)
    out, err = ccpc('--stats', *files)
    print('corpus    ', out.decode().strip())
    reference(os.path.join(HERE, 'corpus.txt'), err + out, update)
    for t in TRACES:
        check_trace(t)
    print('%d echec(s)' % failures)
    return failures != 0


if __name__ == '__main__':
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    CCPC = os.path.abspath(sys.argv[1])
    sys.exit(main('--update' in sys.argv[2:]))
