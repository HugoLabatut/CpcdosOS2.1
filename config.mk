# =====================================================================
#  Configuration du build Cpcdos OS2.1 (GNU Make)
#
#  Ne modifiez pas ce fichier pour votre machine : creez plutot
#  `config.local.mk` (ignore par git) et redefinissez-y les variables,
#  ou passez-les en ligne de commande :  make DJGPP_ROOT=/chemin/vers/djgpp
# =====================================================================

# Racine de la chaine DJGPP (celle fournie par CWC convient).
#  Doit contenir : bin/i586-pc-msdosdjgpp-g++(.exe),
#                  i586-pc-msdosdjgpp/ et lib/gcc/
DJGPP_ROOT ?= C:/Cwc-0.0.95.35/Toolchain/VLianceTool/DJGPP_RT/DJGPP_RT-10.2.0.4

# Prefixe des outils croises
DJGPP_PREFIX ?= i586-pc-msdosdjgpp-

# Dossier de sortie du build (objets, bibliotheques, CPCLDR.EXE)
OUT ?= out

# Dossier Cpcdos a mettre a jour par `make install` (ex. disque de la VM)
#  Par defaut : bin/ du depot
INSTALL_DIR ?= bin

# Compilateur C de cette machine, pour CCPC (make ccpc)
HOSTCC ?= C:/msys64/mingw64/bin/gcc.exe

# QEMU : lancement de Cpcdos sans VMware (make vm-image, make qemu, make vm-trace)
QEMU_DIR   ?= C:/Program Files/qemu
QEMU       ?= $(QEMU_DIR)/qemu-system-i386
QEMU_IMG   ?= $(QEMU_DIR)/qemu-img
PYTHON     ?= python
# Disque VMware d'origine (lu seulement par make vm-image) : a definir dans config.local.mk
VMDK       ?=
# Image de travail, modifiable, distincte du .vmdk
VM_IMAGE   ?= vm/cpcdos.img
# whpx = acceleration materielle Windows ; tcg = emulation, bien plus lente, en repli
QEMU_ACCEL ?= -accel whpx,kernel-irqchip=off -accel tcg
QEMU_FLAGS ?= $(QEMU_ACCEL) -m 2048 -vga std -rtc base=localtime
# Disque de make qemu en SATA : lectures bien plus rapides que l'IDE par defaut
#  IDE : QEMU_DISK = -drive 'file=$(VM_IMAGE),format=raw'
QEMU_DISK  ?= -device ahci,id=sata -device ide-hd,drive=disque,bus=sata.0,bootindex=0 -drive 'id=disque,if=none,format=raw,file=$(VM_IMAGE)'

# VirtualBox : make virtualbox
VBOX_DIR   ?= C:/Program Files/Oracle/VirtualBox
VBOXMANAGE ?= $(VBOX_DIR)/VBoxManage
VBOX_NAME  ?= Cpcdos
# Dossier des machines : la copie de l'image (2 Go) y est faite, dans Cpcdos/
VBOX_FOLDER ?= $(shell cygpath -m -F 40 2>/dev/null || echo "$$HOME")/VirtualBox VMs
# Fenetre (gui) ou sans affichage (headless)
VBOX_TYPE  ?= gui
# Reglages donnes a la creation de la machine (options de VBoxManage modifyvm).
#  Pour les reprendre ensuite : supprimer la machine et ses fichiers dans VirtualBox
VBOX_FLAGS ?= --memory 2048 --cpus 1 --ioapic on --graphicscontroller vboxvga --vram 32 \
	--mouse ps2 --keyboard ps2 --rtcuseutc off --boot1 disk --boot2 none --boot3 none --boot4 none \
	--audio-enabled off --nic1 nat --nictype1 Am79C973
