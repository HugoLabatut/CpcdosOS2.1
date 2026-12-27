#!/usr/bin/env python3
"""Lance un programme DOS dans QEMU, sans Cpcdos, et affiche le fichier RESULTAT.TXT
qu'il laisse dans son dossier.

  dosrun.py IMAGE QEMU PROGRAMME.EXE [arguments] [--timeout S] [--flags "..."]

Tout se passe sur une copie temporaire de l'image, qui n'est pas modifiee.
Code de sortie : 0 si ce fichier se termine par FIN et ne contient pas ERREUR.
"""
import argparse
import os
import shutil
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, '..', 'CCPC', 'tests'))
from engines import copy_sparse  # noqa: E402
from fatimg import Fat32  # noqa: E402

DIR = '/CPCDOS/DOSRUN/'
# mov dx, F4h ; mov al, 1 ; out dx, al ; ret : arrete QEMU (isa-debug-exit)
STOP_COM = bytes.fromhex('baf400b001eec3')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image')
    ap.add_argument('qemu')
    ap.add_argument('programme')
    ap.add_argument('arguments', nargs='*')
    ap.add_argument('--timeout', type=float, default=90)
    ap.add_argument('--flags', default='-accel whpx,kernel-irqchip=off -accel tcg -m 512')
    a = ap.parse_args()

    tmp = tempfile.mkdtemp(prefix='dosrun')
    try:
        img = os.path.join(tmp, 'dos.img')
        copy_sparse(a.image, [img])
        fs = Fat32(img, True)
        with open(a.programme, 'rb') as f:
            fs.put(DIR + 'T.EXE', f.read())
        with open(os.path.join(HERE, '..', 'build', 'djgpp', 'bin', 'CWSDPMI.exe'), 'rb') as f:
            fs.put(DIR + 'CWSDPMI.EXE', f.read())
        fs.put(DIR + 'STOPVM.COM', STOP_COM)
        # Le premier fichier cree apres le demarrage reste vide sous ce FreeDOS
        fs.put('/FDAUTO.BAT', '\r\n'.join([
            '@echo off', 'cd ' + DIR.rstrip('/').replace('/', '\\'), 'echo x > AVANT.TXT', 'T.EXE %s' % ' '.join(a.arguments),
            'STOPVM.COM', '']).encode())
        fs.f.close()
        p = subprocess.Popen([a.qemu, *a.flags.split(), '-no-reboot', '-display', 'none',
                              '-device', 'isa-debug-exit,iobase=0xf4,iosize=1',
                              '-drive', 'file=%s,format=raw,if=ide,cache=unsafe' % img],
                             stdin=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        try:
            p.wait(a.timeout)
        except subprocess.TimeoutExpired:
            print('dosrun : delai de %g s depasse' % a.timeout)
        finally:
            p.kill()
            p.wait()
        fs = Fat32(img)
        text = fs.get(DIR + 'RESULTAT.TXT').decode('cp850')
        fs.f.close()
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    sys.stdout.reconfigure(errors='replace')
    print(text.replace('\r', ''), end='')
    return 0 if text.rstrip().endswith('FIN') and 'ERREUR' not in text else 1


if __name__ == '__main__':
    sys.exit(main())
