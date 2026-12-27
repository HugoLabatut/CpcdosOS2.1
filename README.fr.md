# Cpcdos OS2.1 co-kernel source code.

![](https://cpcdos.net/user/themes/cpcdos/images/logo.png)

Il s'agit bien officiellement du code source du co-noyau Cpcdos OSx.
Cette version sera maintenue à jour jusqu'à ce que la [version OS2.2](https://github.com/SPinti-Software/CpcdosOS2.2) sera prête. (Without FreeDos)

Créé le 15 Juillet 2011.
Code source publié officiellement le 09 Janvier 2021.

#### Informations
_Le projet à été nettoyé, tous les **elements prototype** qui ne fonctionnent plus tel que le boot, GDT, low memory management ...etc, ont étés balayés du projet! Nos excuses s'il reste des morceaux ou des commentaires s'apparentant à ceci dans le code ou bien des morceaux de copyright, vous pouvez y passer outre. La version OS2.1 va finalement rester axé au-dessus de FreeDOS. Pendant que la OS2.2 se développera sans FreeDos_


Platform  | Build Status
 --- | --- 
Windows | [![Build status](https://ci.appveyor.com/api/projects/status/nfkdxmis9s2s4d4s?svg=true)](https://ci.appveyor.com/project/Maeiky/cpcdosos2-1)

## Comment contribuer
- Créez un fork du dépôt sur votre compte GitHub.
- Faites votre contribution tout en testant si cela marche (allez voir le paragraphe sur la compilation ci-dessous).
- Faites un push de vos modifications sur votre fork.
- Créez une pull-request via votre fork. AppVeyor fera des tests pour voir si tout va bien. Le propriétaire du dépôt se chargera de vérifier et, si tout va bien, de merge votre contribution dès que possible !

## Comment compiler
### Avec GNU Make (recommandé)
 - Il faut une chaîne **DJGPP** (GCC 10). FreeBASIC n'est plus nécessaire. Celle fournie par [CWC](https://github.com/VLiance/Cwc) convient (`Toolchain\VLianceTool\DJGPP_RT\DJGPP_RT-10.2.0.4`).
 - Il faut aussi **GNU Make** et un shell POSIX (MSYS2, Git Bash + make, ou Linux).
 - Si votre chaîne n'est pas au chemin par défaut indiqué dans `config.mk`, créez `config.local.mk` avec : `DJGPP_ROOT = C:/chemin/vers/DJGPP_RT-10.2.0.4`
 - À la racine du dépôt :
   - `make config` vérifie la configuration ;
   - `make -j4` construit `out/CPCLDR.EXE` ;
   - `make install` copie le binaire dans `bin/`. Ajoutez `INSTALL_DIR=...` pour cibler un autre dossier, par exemple le disque de la VM.
 - Les objets et bibliothèques sont produits dans `out/`. Les `.a` versionnés du dépôt ne sont pas modifiés.

### Avec CWC (historique)
 - Téléchargez et installez la dernière version de [CWC](https://github.com/VLiance/Cwc)
 - Puis exécutez simplement le fichier `OS2.1\_Make_CpcDos_.cwMake` _associé à CWC_
 - Ces fichiers datent du noyau en FreeBASIC : ils ne construisent plus le noyau actuel.

### Lancer Cpcdos dans QEMU
Aucun disque à monter, et VMware n'est pas nécessaire.
 - Installez [QEMU](https://www.qemu.org/download/#windows) et Python 3. Sous Windows, activez la fonctionnalité « Plateforme de l'hyperviseur Windows », sinon l'émulation est très lente.
 - Dans `config.local.mk`, indiquez le disque VMware d'une VM Cpcdos existante : `VMDK = C:/chemin/vers/disque.vmdk`. Il est seulement lu, puis copié dans `vm/cpcdos.img`.
 - `make qemu` construit le noyau si nécessaire, le copie dans l'image et démarre Cpcdos.
 - `make virtualbox` fait la même chose dans [VirtualBox](https://www.virtualbox.org/), avec sa propre copie de `vm/cpcdos.img`. La machine « Cpcdos » est créée la première fois, dans `VirtualBox VMs` de votre dossier personnel ; ses réglages se changent ensuite dans VirtualBox. Seul le noyau est mis à jour à chaque lancement : pour reprendre toute l'image, supprimez la machine et ses fichiers. Éteignez-la avant de relancer la commande. Autre dossier d'installation : `VBOX_DIR` dans `config.local.mk`.
 - `make vm-put SRC=bin/KRNL/KRNL.CPC DEST=/CPCDOS/KRNL/KRNL.CPC` copie un fichier vers l'image, `make vm-get` fait l'inverse. Fermez QEMU avant.
 - `make vm-trace SCRIPT=mon_script.CPC` exécute un script et récupère sa trace dans `out/`.
 - `make vm-compare SCRIPT=mon_script.CPC` exécute le script ligne par ligne puis en bytecode, et compare les traces ; `make noyau-test` rejoue tous les scripts qui ont une trace de référence (plusieurs minutes).
 - `make pixels-test` vérifie dans QEMU que les boucles de pixels en assembleur donnent les mêmes images que leur référence en C, puis affiche leur vitesse.
 - `make socle-test` vérifie dans QEMU les chaînes C++ du noyau. Le passage du noyau de FreeBASIC à C++ est décrit dans [PORTAGE.md](OS2.1/Cpcdos/PORTAGE.md).
 - `make qemu` présente le disque en SATA, bien plus rapide à lire. Pour revenir à l'IDE, définissez `QEMU_DISK` dans `config.local.mk` (voir `config.mk`).
 - Pour repartir du disque d'origine : supprimez `vm/cpcdos.img`, puis `make vm-image`.
 - Avec l'accélération Windows, un redémarrage demandé depuis Cpcdos (`SYS/ /REBOOT`) ferme QEMU. Relancez `make qemu`.
 - Le noyau lit l'heure avec le compteur de cycles du processeur. En cas de problème d'horloge, `SET CPCDOS_CLOCK=DOS` avant `CPCLDR.EXE` revient à l'horloge DOS.
 - Le noyau arrête le processeur quand il n'a rien à faire. `SET CPCDOS_IDLE=OFF` avant `CPCLDR.EXE` désactive cet arrêt.
 - Le bureau ne renvoie à l'écran que les lignes modifiées. `SET CPCDOS_ZONES=OFF` avant `CPCLDR.EXE` renvoie tout l'écran à chaque image.

### Ensuite
 - Assurez-vous d'avoir une machine virtuelle [éditable](https://github.com/VLiance/VW_Viewer) ou un support USB bootable Cpcdos (Tuto Cpcdos [No1](https://www.youtube.com/user/cpcdososx) [No2](https://www.youtube.com/channel/UCkFCPxJF7ZzmWxW4i5WavCA/videos))
 Il est recommandé d'utiliser [VMware workstation player 16](https://dl.cpcdos.net/PRIVATE/share/VMware-player-16.1.0-17198959.exe) et ne pas avoir installé la version pro sur votre machine, au risque d'avoir moins d'options de configuration de votre carte réseau.
   N'hésitez pas à utiliser une ancienne VM cpcdos déjà configurée pour la mettre à jour.
 - Copiez simplement le nouveau fichier généré `CPCLDR.EXE` dans votre répertoire `\CPCDOS`
 - Executez-le avec votre OS !
 
## Comment participer au projet
Rejoignez le [discord Cpcdos](https://discord.com/invite/3Qm8xDp)

## Liens officiel
- [Site web - cpcdos.net](https://cpcdos.net)
- [Forum - developpez.net](https://www.developpez.net/forums/f2044/systemes/autres-systemes/cpcdos)

## Mettre à jour
- Depuis le [site web](https://cpcdos.net) ci-dessus.
- Directement depuis votre console CpcdosC+ : `sys/ /update-get-install`

## Releases note
 - Nouveautes dans [Version.txt](https://github.com/SPinti-Software/CpcdosOS2.1/blob/dev/OS2.1/Cpcdos/Version.txt)

## Développeur(s)
 - Sébastien FAVIER - Concepteur de Cpcdos depuis 2011 - Papoune de CraftyOS & GoatOS
 
### Contributeurs principaux
 - Mickael BANVILLE ([Maeiky](https://github.com/Maeiky)) - Principal contributeur SDK (CWC, ExeLoader, OpenGL / GZE, VM-Viewer).
 - Meaxy - ElieOS - Expérimentations du système d'exploitation
 - Chrapati - Hexac System - Tutoriels et aides pour la communauté.

### Ultima testers & Développeurs d'OS Cpcdos
 - Léo VACHET - Un papoune de CraftyOS/GoatOS
 - Timothée LUSSIAUD - Un autre papoune de CraftyOS/GoatOS
 - Simon MICHENAUD ([SimonDevelop](https://www.simon-micheneau.fr/about)) - Principal intégrateur backend du site WEB.
 - Esteban CADIC ([Estylo](https://systeme.developpez.com/actu/97935/Apprendre-a-integrer-Cpcdos-Raspberry-Pi-Arduino-une-proposition-de-Estylos/)) - Principal modérateur du [groupe Discord](https://discord.com/invite/3Qm8xDp)
 - Nadir - MineOSX
 - PokeCraft - LeviathanOS
 - iplux - MaverickOS
 - FicelleYTB
 - Climax
 - D3nX
 - 04Kylian - FireFlyOS
 - Léo ENDOR
 - NiceY0mi - NoobOS
 - vip181

[Le reste ici](https://cpcdos.net/fr/contributors)

_La plupart des systèmes cités ci-dessus sont opensource_

### Remerciements & Contributions
 - [Keyboard-Slayer](https://github.com/Keyboard-Slayer)
 - [d0p1](https://github.com/d0p1s4m4)
 - [supercyp](https://github.com/Supercip971)
 - [Monax](https://github.com/sleepy-monax)
 - [alexbelm48](https://github.com/alexbelm48)
 - [PolentesAxel](https://github.com/PolentesAxel)
 
 
_Les membres contributeur & ex-contributeurs, s'il manque votre nom, n'hésitez pas à vous rajouter ou modifier votre pseudo_
