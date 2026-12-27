#!/usr/bin/env python3
"""Rejoue dans le noyau tous les scripts qui ont une trace de reference (make noyau-test).

  noyau.py IMAGE QEMU CPCLDR.EXE DOSSIER [-j N] [noms...]

Chaque ligne passe par engines.py. Avec des noms (A0, G3...), seulement ceux-la.
"""
import argparse
import glob
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
# (options, script, fichiers qu'il utilise)
SCRIPTS = [([], 'phase2/%s.CPC' % n, ['phase2/[C-X]*.CPC']) for n in ('A0', 'A1', 'A3', 'A4', 'A5')]
SCRIPTS += [(['--boot'], 'phase0/F2.CPC', ['phase0/F1.CPC']), ([], 'phase4/G0.CPC', ['phase4/G0B.CPC'])]
SCRIPTS += [(['--desktop'], 'phase4/G%d.CPC' % n, []) for n in range(1, 7)]
SCRIPTS += [([], 'phase6/%s.CPC' % n, []) for n in ('C0', 'C1', 'F0', 'H0')]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ('image', 'qemu', 'kernel', 'out'):
        ap.add_argument(x)
    ap.add_argument('noms', nargs='*')
    ap.add_argument('-j', type=int, default=2, help='scripts en meme temps (deux machines chacun)')
    a = ap.parse_args()

    def run(job):
        options, script, others = job
        name = os.path.splitext(os.path.basename(script))[0]
        files = [os.path.join(HERE, script)] + sorted(f for o in others for f in glob.glob(os.path.join(HERE, o)))
        p = subprocess.run([sys.executable, os.path.join(HERE, 'engines.py'), a.image, a.qemu, a.kernel,
                            os.path.join(a.out, name), *options, '--timeout', '90', *files],
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace')
        print('%s %s\n%s' % (name, 'OK' if p.returncode == 0 else 'ECHEC', p.stdout.rstrip()), flush=True)
        return p.returncode != 0

    jobs = [j for j in SCRIPTS if not a.noms or os.path.splitext(os.path.basename(j[1]))[0] in a.noms]
    with ThreadPoolExecutor(a.j) as ex:
        bad = sum(ex.map(run, jobs))
    print('%d scripts, %d en echec' % (len(jobs), bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
