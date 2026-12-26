#!/usr/bin/env python3
"""Lit et ecrit des fichiers dans une image disque brute FAT32 (sans la monter).

  fatimg.py IMAGE ls   [/DOSSIER]
  fatimg.py IMAGE get  /CHEMIN/FICHIER  destination
  fatimg.py IMAGE put  source  /CHEMIN/FICHIER     (cree les dossiers manquants)
  fatimg.py IMAGE rm   /CHEMIN/FICHIER

Premiere partition du MBR uniquement. Les noms crees sont au format 8.3 ; un
fichier existant est aussi retrouve par son nom long. L'image ne doit pas etre
utilisee par un emulateur pendant l'ecriture.
"""
import datetime
import struct
import sys

EOC = 0x0FFFFFF8


class FatError(Exception):
    pass


class Fat32:
    def __init__(self, path, write=False):
        self.f = open(path, 'r+b' if write else 'rb')
        mbr = self._read(0, 512)
        if mbr[510:] != b'\x55\xaa' or mbr[446 + 4] not in (0x0B, 0x0C):
            raise FatError('partition FAT32 introuvable')
        self.base = struct.unpack_from('<I', mbr, 454)[0] * 512
        b = self._read(self.base, 512)
        self.bps, self.spc, reserved, self.nfats = struct.unpack_from('<HBHB', b, 11)
        total, self.fatsz = struct.unpack_from('<II', b, 32)
        self.root, self.fsinfo = struct.unpack_from('<IH', b, 44)
        self.csize = self.bps * self.spc
        self.fatpos = self.base + reserved * self.bps
        data = reserved + self.nfats * self.fatsz
        self.datapos = self.base + data * self.bps
        self.nclus = (total - data) // self.spc
        self.fat = bytearray(self._read(self.fatpos, self.fatsz * self.bps))
        self.dirty = set()

    def _read(self, pos, n):
        self.f.seek(pos)
        return self.f.read(n)

    def _write(self, pos, data):
        self.f.seek(pos)
        self.f.write(data)

    # --- table d'allocation -------------------------------------------
    def next(self, c):
        return struct.unpack_from('<I', self.fat, c * 4)[0] & 0x0FFFFFFF

    def link(self, c, v):
        old = struct.unpack_from('<I', self.fat, c * 4)[0]
        struct.pack_into('<I', self.fat, c * 4, (old & 0xF0000000) | v)
        self.dirty.add(c * 4 // self.bps)

    def chain(self, c):
        out = []
        while 2 <= c < EOC:
            out.append(c)
            if len(out) > self.nclus:
                raise FatError('chaine de clusters en boucle')
            c = self.next(c)
        return out

    def alloc(self, n):
        out = []
        for c in range(2, self.nclus + 2):
            if len(out) == n:
                break
            if self.next(c) == 0:
                out.append(c)
        if len(out) < n:
            raise FatError('disque plein')
        for i, c in enumerate(out):
            self.link(c, out[i + 1] if i + 1 < n else 0x0FFFFFFF)
        return out

    def release(self, c):
        for x in self.chain(c):
            self.link(x, 0)

    def flush(self):
        for s in sorted(self.dirty):
            part = self.fat[s * self.bps:(s + 1) * self.bps]
            for k in range(self.nfats):
                self._write(self.fatpos + (k * self.fatsz + s) * self.bps, part)
        if self.dirty and self.fsinfo not in (0, 0xFFFF):
            # Compteur de clusters libres : 0xFFFFFFFF = inconnu, DOS le recalcule
            self._write(self.base + self.fsinfo * self.bps + 488, b'\xff' * 8)
        self.dirty.clear()
        self.f.flush()

    # --- donnees -------------------------------------------------------
    def cpos(self, c):
        return self.datapos + (c - 2) * self.csize

    def data(self, c):
        return b''.join(self._read(self.cpos(x), self.csize) for x in self.chain(c))

    def store(self, clusters, data):
        for i, c in enumerate(clusters):
            part = data[i * self.csize:(i + 1) * self.csize]
            self._write(self.cpos(c), part.ljust(self.csize, b'\0'))

    # --- dossiers ------------------------------------------------------
    def entries(self, dirclus):
        """(nom court, nom long, attributs, cluster, taille, offset, offsets LFN)"""
        raw, lfn, slots = self.data(dirclus), {}, []
        for o in range(0, len(raw), 32):
            e = raw[o:o + 32]
            if e[0] == 0:
                return
            if e[0] == 0xE5:
                lfn, slots = {}, []
                continue
            if e[11] == 0x0F:
                lfn[e[0] & 0x1F] = e[1:11] + e[14:26] + e[28:32]
                slots.append(o)
                continue
            name = e[:8].decode('cp850').rstrip()
            ext = e[8:11].decode('cp850').rstrip()
            long = b''.join(lfn[k] for k in sorted(lfn)).decode('utf-16le', 'replace')
            if not e[11] & 8:
                clus = struct.unpack_from('<H', e, 20)[0] << 16 | struct.unpack_from('<H', e, 26)[0]
                yield (name + ('.' + ext if ext else ''), long.split('\0')[0], e[11],
                       clus, struct.unpack_from('<I', e, 28)[0], o, slots)
            lfn, slots = {}, []

    def find(self, dirclus, name):
        n = name.upper()
        for e in self.entries(dirclus):
            if n in (e[0].upper(), e[1].upper()):
                return e
        return None

    def walk(self, parts, create=False):
        c = self.root
        for p in parts:
            e = self.find(c, p)
            if e is None:
                if not create:
                    raise FatError('dossier introuvable : ' + p)
                new = self.alloc(1)[0]
                dot = self.entry(b'.          ', 0x10, new, 0)
                up = self.entry(b'..         ', 0x10, 0 if c == self.root else c, 0)
                self.store([new], dot + up)
                self.add(c, self.entry(self.short(p), 0x10, new, 0))
                c = new
            elif not e[2] & 0x10:
                raise FatError(p + " n'est pas un dossier")
            else:
                c = e[3] or self.root
        return c

    @staticmethod
    def short(name):
        base, _, ext = name.upper().rpartition('.') if '.' in name else (name.upper(), '', '')
        ok = set("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!#$%&'()-@^_`{}~")
        if not 1 <= len(base) <= 8 or len(ext) > 3 or not set(base + ext) <= ok:
            raise FatError('nom non 8.3 : ' + name)
        return (base.ljust(8) + ext.ljust(3)).encode('ascii')

    @staticmethod
    def entry(name11, attr, clus, size):
        t = datetime.datetime.now()
        d = (max(t.year, 1980) - 1980) << 9 | t.month << 5 | t.day
        h = t.hour << 11 | t.minute << 5 | t.second // 2
        return struct.pack('<11sBBBHHHHHHHI', name11, attr, 0, 0, h, d, d,
                           clus >> 16, h, d, clus & 0xFFFF, size)

    def poke(self, dirclus, off, data):
        c = self.chain(dirclus)[off // self.csize]
        self._write(self.cpos(c) + off % self.csize, data)

    def add(self, dirclus, entry):
        raw = self.data(dirclus)
        for o in range(0, len(raw), 32):
            if raw[o] in (0, 0xE5):
                self.poke(dirclus, o, entry)
                return
        new = self.alloc(1)[0]
        self.store([new], entry)
        self.link(self.chain(dirclus)[-1], new)

    # --- operations ----------------------------------------------------
    @staticmethod
    def split(path):
        parts = [p for p in path.replace('\\', '/').split('/') if p]
        if not parts:
            raise FatError('chemin vide')
        return parts[:-1], parts[-1]

    def get(self, path):
        d, n = self.split(path)
        e = self.find(self.walk(d), n)
        if e is None or e[2] & 0x10:
            raise FatError('fichier introuvable : ' + path)
        return self.data(e[3])[:e[4]]

    def put(self, path, data):
        d, n = self.split(path)
        dirclus = self.walk(d, create=True)
        e = self.find(dirclus, n)
        if e and e[2] & 0x10:
            raise FatError(path + ' est un dossier')
        if e is None:
            self.short(n)
        # Les nouvelles donnees sont ecrites avant de liberer les anciennes
        cl = self.alloc(-(-len(data) // self.csize)) if data else []
        self.store(cl, data)
        first = cl[0] if cl else 0
        if e:
            raw = self.data(dirclus)[e[5]:e[5] + 32]
            new = raw[:11] + self.entry(raw[:11], e[2] | 0x20, first, len(data))[11:]
            self.poke(dirclus, e[5], new)
            self.release(e[3])
        else:
            self.add(dirclus, self.entry(self.short(n), 0x20, first, len(data)))
        self.flush()

    def rm(self, path):
        d, n = self.split(path)
        dirclus = self.walk(d)
        e = self.find(dirclus, n)
        if e is None or e[2] & 0x10:
            raise FatError('fichier introuvable : ' + path)
        for o in e[6] + [e[5]]:
            self.poke(dirclus, o, b'\xe5')
        self.release(e[3])
        self.flush()


def main(a):
    if len(a) < 2 or (a[1], len(a)) not in (('ls', 2), ('ls', 3), ('get', 4), ('put', 4), ('rm', 3)):
        sys.exit(__doc__)
    try:
        fs = Fat32(a[0], write=a[1] in ('put', 'rm'))
        if a[1] == 'ls':
            parts = [p for p in (a[2] if len(a) > 2 else '').replace('\\', '/').split('/') if p]
            for e in fs.entries(fs.walk(parts)):
                print('%10s  %-12s %s' % ('<DIR>' if e[2] & 16 else e[4], e[0], e[1]))
        elif a[1] == 'get':
            data = fs.get(a[2])
            with open(a[3], 'wb') as f:
                f.write(data)
        elif a[1] == 'put':
            with open(a[2], 'rb') as f:
                fs.put(a[3], f.read())
        else:
            fs.rm(a[2])
    except (FatError, OSError) as e:
        sys.exit('fatimg : %s' % e)


if __name__ == '__main__':
    main(sys.argv[1:])
