# =====================================================================
#  Configuration du build Cpcdos OS2.1 (GNU Make)
#
#  Ne modifiez pas ce fichier pour votre machine : creez plutot
#  `config.local.mk` (ignore par git) et redefinissez-y les variables,
#  ou passez-les en ligne de commande :  make DJGPP_ROOT=/chemin/vers/djgpp
# =====================================================================

# Racine de la chaine DJGPP + FreeBASIC (celle fournie par CWC convient).
#  Doit contenir : bin/i586-pc-msdosdjgpp-g++(.exe), FreeBASIC/fbc(.exe),
#                  i586-pc-msdosdjgpp/ et lib/gcc/
DJGPP_ROOT ?= C:/Cwc-0.0.95.35/Toolchain/VLianceTool/DJGPP_RT/DJGPP_RT-10.2.0.4

# Prefixe des outils croises
DJGPP_PREFIX ?= i586-pc-msdosdjgpp-

# Compilateur FreeBASIC (cible DOS)
FBC ?= $(DJGPP_ROOT)/FreeBASIC/fbc.exe

# Ancien interpreteur CpcdosC+ : 1 = present (CCP/ /ENGINE = LEGACY), 0 = noyau sans lui
LEGACY ?= 1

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
