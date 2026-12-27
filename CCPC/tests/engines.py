#!/usr/bin/env python3
"""Compare dans QEMU les deux facons dont la VM du noyau execute un script, et sa trace de reference.

  engines.py IMAGE QEMU CPCLDR.EXE DOSSIER [--boot|--desktop] [--timeout S] [--enregistrer] script.CPC [autres fichiers...]

Deux machines tournent ensemble, chacune sur sa copie de l'image (dossier temporaire) :
  vm      trace complete (moteur exact, ligne par ligne)
  vm2     variables seulement (bytecode)
La trace de vm est aussi comparee a CCPC/tests/noyau/<dossier>_<script>.trace.gz si ce
fichier existe : ce sont les traces de l'interpreteur d'origine (FreeBASIC), prises avant
son retrait. --enregistrer remplace ce fichier par la trace obtenue.
Les traces restent dans DOSSIER. Code de retour : 0 si elles sont identiques.
Avec plusieurs threads (bureau), l'ordre des evenements peut varier a la fin.
"""
import argparse
import gzip
import os
import re
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.join(HERE, '..', '..', 'tools')
sys.path[:0] = [HERE, TOOLS]
from fatimg import Fat32, FatError            # noqa: E402
from vmtest import events           # noqa: E402

RUNS = (('vm', '1'), ('vm2', '2'))
REFERENCES = os.path.join(HERE, 'noyau')


def reference(script):
    d, n = os.path.split(os.path.abspath(script))
    return os.path.join(REFERENCES, '%s_%s.trace.gz' % (os.path.basename(d), os.path.splitext(n)[0]))


def copy_sparse(src, dsts):
    """L'image fait 2 Go, presque vides : une seule lecture, seuls les blocs utiles sont ecrits."""
    for d in dsts:
        open(d, 'wb').close()
        if os.name == 'nt':
            subprocess.run(['fsutil', 'sparse', 'setflag', os.path.abspath(d)], stdout=subprocess.DEVNULL)
    zero = bytes(1 << 20)
    out = [open(d, 'r+b') for d in dsts]
    with open(src, 'rb') as f:
        for g in out:
            g.truncate(os.path.getsize(src))
        while True:
            d = f.read(1 << 20)
            if not d:
                break
            if d != zero[:len(d)]:
                for g in out:
                    g.seek(f.tell() - len(d))
                    g.write(d)
    for g in out:
        g.close()


def overlay(fs):
    """Copie dans l'image les scripts graphiques du depot et les medias qui manquent : l'image installee peut etre ancienne."""
    root, n = os.path.normpath(os.path.join(HERE, '..', '..', 'bin')), 0
    for d, always in (('KRNL/CONFIG/ENV_GUI', True), ('KRNL/CONFIG/EXT', True), ('OS/MEDIA/GUI', False)):
        for base, _, names in os.walk(os.path.join(root, d)):
            for f in names:
                full = os.path.join(base, f)
                dst = '/CPCDOS/' + os.path.relpath(full, root).replace(os.sep, '/')
                try:
                    old = fs.get(dst)
                except FatError:
                    old = None
                if old is not None and not always:
                    continue
                with open(full, 'rb') as g:
                    new = g.read()
                if new != old:
                    fs.put(dst, new)
                    n += 1
    return n


def load(path, keep=lambda x: True):
    with (gzip.open if path.endswith('.gz') else open)(path, 'rb') as f:
        out = [x for x in events(f.read()) if keep(x)]
    # Les handles sont tires au hasard : on les numerote dans l'ordre d'apparition
    ids = {}
    for x in out:
        for h in re.findall(rb'#RENVOIDEBUG:(\d+)', x):
            ids.setdefault(h, b'<H%d>' % len(ids))
    for x in out:
        m = re.match(rb'V\t\d\t[^\t]*HANDLE[^\t]*\t(\d{3,})$', x, re.I)
        if m:
            ids.setdefault(m.group(1), b'<H%d>' % len(ids))
    if ids:
        num = re.compile(rb'(?<![\d.])(' + b'|'.join(ids) + rb')(?![\d.])')
        use = re.compile(rb'HANDLE|RENVOI|RETURN|RETOUR', re.I)
        out = [num.sub(lambda m: ids[m.group(1)], x) if x[:1] != b'L' and use.search(x) else x for x in out]
    return out


def variables(path):
    # Le bytecode ne pose _EXE_PATH_ que s'il est lu. La fenetre de copie se
    # rafraichit plus ou moins souvent selon la vitesse de la machine
    skip = re.compile(rb'V\t\d\t([^\t]*_EXE_PATH_|CHANGED\t|COPY_GUI_|CPC_SYS\.IO\.COPY_GUI\.)', re.I)
    return load(path, lambda x: x[:1] == b'V' and not skip.match(x))


def coupee(path):
    with (gzip.open if path.endswith('.gz') else open)(path, 'rb') as f:
        return b'CCPC-TRACE fin' not in f.read()


def compare(name, a, b, cut=False):
    # cut : trace interrompue par le delai (bureau), la fin peut manquer un peu
    n = 0
    while n < min(len(a), len(b)) and a[n] == b[n]:
        n += 1
    if n == len(a) == len(b):
        print('%-12s %5d evenements identiques' % (name, n))
        return 0
    if cut and n == min(len(a), len(b)) and n >= 0.98 * max(len(a), len(b)):
        print('%-12s %5d evenements identiques, puis trace interrompue par le delai' % (name, n))
        return 0
    print('ECHEC %s : %d et %d evenements, difference au numero %d' % (name, len(a), len(b), n))
    for x in a[max(0, n - 3):n]:
        print('   ', x)
    print('  <', a[n:n + 1], '\n  >', b[n:n + 1])
    return 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ('image', 'qemu', 'kernel', 'out'):
        ap.add_argument(x)
    ap.add_argument('scripts', nargs='+')
    ap.add_argument('--boot', action='store_true', help='avec tout le demarrage de KRNL.CPC')
    ap.add_argument('--desktop', action='store_true', help='demarrage complet mais non trace, pour les scripts du bureau')
    ap.add_argument('--enregistrer', action='store_true', help='la trace obtenue devient la reference')
    ap.add_argument('--timeout', default='50')
    ap.add_argument('--flags', default='-accel whpx,kernel-irqchip=off -accel tcg -m 512 -vga std')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    trace = {n: os.path.join(a.out, n + '.trace') for n, _ in RUNS}
    # Dossier temporaire du systeme : NTFS, donc copies creuses (pas en exFAT)
    tmp = tempfile.mkdtemp(prefix='ccpc')
    images, jobs = {n: os.path.join(tmp, n + '.img') for n in trace}, []
    try:
        copy_sparse(a.image, list(images.values()))
        with open(a.kernel, 'rb') as f:
            kernel = f.read()
        for n, level in RUNS:
            if os.path.exists(trace[n]):
                os.remove(trace[n])
            img = images[n]
            fs = Fat32(img, True)
            fs.put('/CPCDOS/CPCLDR.EXE', kernel)
            overlay(fs)
            fs.f.close()
            jobs.append((n, subprocess.Popen(
                [sys.executable, os.path.join(TOOLS, 'vmtrace.py'), img, a.qemu, trace[n], *a.scripts,
                 '--level', level, *(['--boot'] if a.boot else [] if a.desktop else ['--bare']),
                 '--timeout', a.timeout, '--flags', a.flags],
                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace')))
        for n, p in jobs:
            print('%-8s %s' % (n, p.communicate()[0].strip().split('\n')[-1]))
    finally:
        for _, p in jobs:
            if p.poll() is None:
                p.kill()
        shutil.rmtree(tmp, ignore_errors=True)
    lost = [n for n in trace if not os.path.exists(trace[n])]
    if lost:
        sys.exit('engines : pas de trace pour ' + ', '.join(lost))
    ref, bad = reference(a.scripts[0]), 0
    if a.enregistrer:
        with open(trace['vm'], 'rb') as f, open(ref, 'wb') as g:
            g.write(gzip.compress(f.read(), 9, mtime=0))
        print('reference enregistree :', ref)
    if os.path.exists(ref):
        bad = compare('reference', load(ref), load(trace['vm']), coupee(trace['vm']))
    else:
        print('pas de reference pour ce script')
    return bad + compare('bytecode', variables(trace['vm']), variables(trace['vm2']),
                         coupee(trace['vm']) or coupee(trace['vm2'])) and 1


if __name__ == '__main__':
    sys.exit(main())
