#!/usr/bin/env python3
"""Execute un script CpcdosC+ sous trace dans QEMU, sans intervention.

  vmtrace.py IMAGE QEMU sortie.trace script.CPC [autres fichiers...]
             [--timeout S] [--boot|--bare] [--engine VM|LEGACY] [--level 1|2] [--show] [--flags "options QEMU"]

Les fichiers sont copies dans /CPCDOS/CCPC/TESTS/RUN, puis KRNL.CPC est complete
le temps du test pour lancer le premier d'entre eux sous CCP/ /TRACE et redemarrer
(QEMU s'arrete alors, grace a -no-reboot). KRNL.CPC est restaure a la fin.
Avec --boot, la trace commence des la premiere ligne de KRNL.CPC.
Avec --bare, KRNL.CPC ne contient que le test : le demarrage est plus court.
Avec --engine, KRNL.CPC ne fait que choisir le moteur puis lancer sa propre copie
(KRNL2.CPC) : le demarrage passe donc lui aussi par ce moteur.
--level 2 : seulement les variables, seul mode ou la VM utilise son bytecode.
Code de retour : 0 si la trace est complete, 1 sinon (capture dans sortie.png).
"""
import argparse
import json
import os
import shlex
import socket
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fatimg import Fat32, FatError  # noqa: E402

KRNL = '/CPCDOS/KRNL/KRNL.CPC'
SAVE = '/CPCDOS/KRNL/KRNL.SAV'
KRNL2 = '/CPCDOS/KRNL/KRNL2.CPC'
RUN = '/CPCDOS/CCPC/TESTS/RUN/'
LOG = '/CPCDOS/TRACE.LOG'


def exists(fs, path):
    d, n = fs.split(path)
    try:
        return fs.find(fs.walk(d), n) is not None
    except FatError:
        return False


def restore(image):
    fs = Fat32(image, True)
    if exists(fs, SAVE):
        fs.put(KRNL, fs.get(SAVE))
        fs.rm(SAVE)
    if exists(fs, KRNL2):
        fs.rm(KRNL2)


def screenshot(port, path):
    with socket.create_connection(('127.0.0.1', port), 5) as s:
        f = s.makefile('rw')
        f.readline()
        for cmd in ({'execute': 'qmp_capabilities'},
                    {'execute': 'screendump', 'arguments': {'filename': path, 'format': 'png'}}):
            f.write(json.dumps(cmd) + '\n')
            f.flush()
            while 'return' not in (r := json.loads(f.readline())) and 'error' not in r:
                pass


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('image')
    ap.add_argument('qemu')
    ap.add_argument('out')
    ap.add_argument('scripts', nargs='+')
    ap.add_argument('--timeout', type=int, default=90)
    ap.add_argument('--boot', action='store_true', help='trace aussi le demarrage')
    ap.add_argument('--bare', action='store_true', help='sans le demarrage de KRNL.CPC')
    ap.add_argument('--engine', choices=('VM', 'LEGACY'), help='CCP/ /ENGINE')
    ap.add_argument('--level', type=int, choices=(1, 2), default=1, help='CCP/ /TRACE')
    ap.add_argument('--show', action='store_true', help='affiche la fenetre QEMU')
    ap.add_argument('--qmp', type=int, default=0, help='port QMP, pour piloter la souris par exemple')
    ap.add_argument('--flags', default='-m 2048 -vga std')
    a = ap.parse_args()

    restore(a.image)            # reste d'un test interrompu
    fs = Fat32(a.image, True)
    krnl = fs.get(KRNL)
    for s in a.scripts:
        with open(s, 'rb') as f:
            fs.put(RUN + os.path.basename(s).upper(), f.read())
    if exists(fs, LOG):
        fs.rm(LOG)
    main_script = RUN[len('/CPCDOS/'):].replace('/', '\\') + os.path.basename(a.scripts[0]).upper()
    start = 'CCP/ /TRACE = %d' % a.level
    tail = ['', '' if a.boot else start, 'EXE/ & ' + main_script, 'CCP/ /TRACE = 0',
            'ccp/ /pause 3000', 'SYS/ /REBOOT', '']
    fs.put(SAVE, krnl)
    # Avec --boot, les numeros de ligne de KRNL.CPC sont decales de 1
    head = (start + '\r\n').encode('ascii') if a.boot else b''
    body = (b'' if a.bare else krnl) + '\r\n'.join(tail).encode('ascii')
    if a.engine:
        head += ('CCP/ /ENGINE = %s\r\nEXE/ & KRNL\\KRNL2.CPC\r\n' % a.engine).encode('ascii')
        fs.put(KRNL2, body)
        body = b''
    fs.put(KRNL, head + body)
    fs.f.close()

    with socket.socket() as s:
        s.bind(('127.0.0.1', a.qmp))
        port = s.getsockname()[1]
    cmd = [a.qemu] + shlex.split(a.flags) + [
           '-no-reboot', '-drive', 'file=%s,format=raw,if=ide,cache=unsafe' % a.image,
           '-qmp', 'tcp:127.0.0.1:%d,server=on,wait=off' % port]
    if not a.show:
        cmd += ['-display', 'none']
    p = subprocess.Popen(cmd)
    try:
        p.wait(a.timeout)
        print('QEMU arrete, code', p.returncode)
    except subprocess.TimeoutExpired:
        png = os.path.splitext(os.path.abspath(a.out))[0] + '.png'
        try:
            screenshot(port, png.replace('\\', '/'))
            print('delai de %d s depasse, ecran : %s' % (a.timeout, png))
        except OSError as e:
            print('delai depasse, pas de capture :', e)
    finally:
        if p.poll() is None:
            p.kill()
            p.wait()
        restore(a.image)

    try:
        data = Fat32(a.image).get(LOG)
    except FatError as e:
        sys.exit('vmtrace : %s' % e)
    with open(a.out, 'wb') as f:
        f.write(data)
    done = b'CCPC-TRACE fin' in data
    print('%s : %d evenements, %s' % (a.out, data.count(b'\n'), 'complete' if done else 'INCOMPLETE'))
    return 0 if done else 1


if __name__ == '__main__':
    sys.exit(main())
