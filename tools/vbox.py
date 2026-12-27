"""Lance Cpcdos dans VirtualBox (make virtualbox)

  vbox.py VBoxManage nom dossier preparer image [options de modifyvm...]
  vbox.py VBoxManage nom dossier demarrer [gui|headless]

"preparer" cree la machine la premiere fois, avec son propre disque : une copie de l'image,
dossier/nom/cpcdos.img. Un fichier .vmdk de quelques lignes la presente a VirtualBox, et
tools/fatimg.py peut toujours y ecrire. Supprimer la machine avec ses fichiers efface la
copie, jamais l'image d'origine. Les reglages se changent ensuite dans VirtualBox."""
import os
import shutil
import subprocess
import sys
import uuid


def arret(message):
    sys.exit('!! ' + message)


class Machine:
    def __init__(self, outil, nom, dossier):
        self.outil, self.nom = outil, nom
        self.base = os.path.abspath(dossier)
        self.dossier = os.path.join(self.base, nom)
        self.fichier = os.path.join(self.dossier, nom + '.vbox')
        self.copie = os.path.join(self.dossier, 'cpcdos.img')
        self.disque = os.path.join(self.dossier, 'cpcdos.vmdk')

    def vbox(self, *args, echec=True):
        try:
            r = subprocess.run([self.outil, *args], capture_output=True, text=True, errors='replace')
        except OSError:
            arret('VBoxManage introuvable : installez VirtualBox ou definissez VBOX_DIR dans config.local.mk')
        if r.returncode and echec:
            arret('VBoxManage %s\n%s' % (args[0], r.stderr.strip()))
        return r

    def infos(self):
        """Etat de la machine, None si elle n'existe pas"""
        r = self.vbox('showvminfo', self.nom, '--machinereadable', echec=False)
        if r.returncode:
            if 'VBOX_E_OBJECT_NOT_FOUND' in r.stderr:
                return None
            arret(r.stderr.strip())
        champs = {}
        for ligne in r.stdout.splitlines():
            cle, _, valeur = ligne.partition('=')
            champs[cle.strip('"')] = valeur.strip('"').replace('\\\\', '\\')
        return champs

    def creer_disque(self, image):
        """Copie l'image et ecrit le .vmdk qui la designe, s'ils n'existent pas"""
        os.makedirs(self.dossier, exist_ok=True)
        if not os.path.exists(self.copie):
            print('Copie de %s vers %s' % (image, self.copie), flush=True)
            shutil.copyfile(image, self.copie + '.tmp')
            os.replace(self.copie + '.tmp', self.copie)
        if os.path.exists(self.disque):
            return
        secteurs, reste = divmod(os.path.getsize(self.copie), 512)
        if reste:
            arret("la taille de %s n'est pas un multiple de 512" % self.copie)
        with open(self.disque, 'w', newline='\n') as f:
            f.write('\n'.join([
                '# Disk DescriptorFile', 'version=1', 'CID=fffffffe', 'parentCID=ffffffff',
                'createType="monolithicFlat"', '',
                '# Extent description', 'RW %d FLAT "%s" 0' % (secteurs, os.path.basename(self.copie)), '',
                '# The Disk Data Base', '#DDB', '',
                'ddb.virtualHWVersion = "4"', 'ddb.adapterType = "ide"',
                'ddb.geometry.cylinders = "%d"' % min(secteurs // (16 * 63), 16383),
                'ddb.geometry.heads = "16"', 'ddb.geometry.sectors = "63"',
                'ddb.uuid.image = "%s"' % uuid.uuid4(),
                'ddb.uuid.parent = "%s"' % uuid.UUID(int=0), '']))

    def preparer(self, image, options):
        infos = self.infos()
        if not infos and os.path.exists(self.fichier):
            # Retiree de VirtualBox en gardant ses fichiers : la remettre
            self.vbox('registervm', self.fichier)
            infos = self.infos()
        if infos:
            if os.path.normcase(os.path.abspath(infos.get('CfgFile', ''))) != os.path.normcase(self.fichier):
                arret('une autre machine VirtualBox s\'appelle deja "%s" : changez VBOX_NAME' % self.nom)
            etat = infos.get('VMState')
            if etat not in ('poweroff', 'aborted'):
                arret('la machine "%s" n\'est pas eteinte (%s) : eteignez-la, sans enregistrer son etat' % (self.nom, etat))
            if os.path.normcase(self.disque) not in [os.path.normcase(v) for v in infos.values()]:
                arret('"%s" n\'utilise plus %s (instantane ?) : supprimez l\'instantane ou la machine dans VirtualBox'
                      % (self.nom, self.disque))
            return

        self.creer_disque(image)
        self.vbox('createvm', '--name', self.nom, '--ostype', 'DOS', '--basefolder', self.base, '--register')
        try:
            self.vbox('modifyvm', self.nom, *options)
            self.vbox('storagectl', self.nom, '--name', 'SATA', '--add', 'sata', '--portcount', '1', '--bootable', 'on')
            self.vbox('storageattach', self.nom, '--storagectl', 'SATA', '--port', '0', '--device', '0',
                      '--type', 'hdd', '--medium', self.disque)
        except SystemExit:
            # Ne rien laisser a moitie fait : la copie se refait
            self.vbox('unregistervm', self.nom, '--delete', echec=False)
            raise
        print('Machine VirtualBox "%s" creee' % self.nom)

    def demarrer(self, affichage):
        self.vbox('startvm', self.nom, '--type', affichage)
        print('"%s" demarre dans VirtualBox' % self.nom)


if __name__ == '__main__':
    if len(sys.argv) < 5 or sys.argv[4] not in ('preparer', 'demarrer'):
        sys.exit(__doc__)
    m = Machine(*sys.argv[1:4])
    if sys.argv[4] == 'preparer':
        if len(sys.argv) < 6:
            sys.exit(__doc__)
        m.preparer(sys.argv[5], sys.argv[6:])
    else:
        m.demarrer(sys.argv[5] if len(sys.argv) > 5 else 'gui')
