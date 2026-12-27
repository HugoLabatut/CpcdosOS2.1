# =====================================================================
#  Build Cpcdos OS2.1 : GNU Make, remplace la chaine CWC (.cwMake)
#
#    make               construit out/CPCLDR.EXE
#    make libs          construit seulement les bibliotheques
#    make install       copie CPCLDR.EXE dans $(INSTALL_DIR) (bin/ par defaut)
#    make clean         supprime out/
#    make config        affiche la configuration detectee
#
#    make qemu          lance Cpcdos dans QEMU avec le CPCLDR.EXE construit
#    make virtualbox    la meme chose dans VirtualBox, sur une copie de l'image
#    make vm-image      cree l'image QEMU depuis le disque VMware (VMDK=...)
#    make vm-put SRC=fichier DEST=/CPCDOS/...    copie vers l'image (vm-get : inverse)
#    make vm-trace SCRIPT=x.CPC                  execute un script sous trace
#    make vm-compare SCRIPT=x.CPC                compare la VM exacte, le bytecode et la trace de reference
#    make noyau-test    la meme chose pour tous les scripts qui ont une reference
#
#    make pixels-test   verifie les boucles de pixels (C = assembleur = resultats de reference)
#    make socle-test    verifie les chaines C++ du noyau
#
#    make ccpc          construit le compilateur CCPC pour ce PC
#    make ccpc-test     construit et teste CCPC
#    make ccpc-bench    mesure la VM sur CCPC/bench
#    make ccpc-dos      construit CCPC pour DOS (DJGPP)
#
#  Configuration : config.mk (valeurs par defaut), config.local.mk (votre machine)
#
#  Etapes :
#    1. libkrnl.a   C++ DJGPP  OS2.1/Cpcdos/*/*.cpp
#    2. libcpnti.a  C++ DJGPP  OS2.1/CPinti         (core debug fs io network)
#    3. libwrp.a    C++ DJGPP  CONTRIB/_CPC_WPR.cpp + objets precompiles
#    4. libccpc.a   C DJGPP    CCPC/src             (VM CpcdosC+ du noyau)
#    5. CPCLDR.EXE  edition de liens g++ (OS2.1/Cpcdos/cpcdos.ld)
#
#  Rien n'est ecrit hors de $(OUT) : les .a versionnes du depot ne sont
#  pas modifies.
# =====================================================================

include config.mk
-include config.local.mk

# ---------------------------------------------------------------------
#  Chemins : forme native (C:/...) pour les outils Windows et les @cfg,
#  forme POSIX (/c/...) pour le PATH de msys. Sous Linux, cygpath est
#  absent et les deux formes sont identiques.
# ---------------------------------------------------------------------
native = $(shell cygpath -m '$(1)' 2>/dev/null || echo '$(1)')
posix  = $(shell cygpath -u '$(1)' 2>/dev/null || echo '$(1)')

ROOT        := $(call native,$(CURDIR))
OUT_ABS     := $(call native,$(abspath $(OUT)))
DJGPP_POSIX := $(call posix,$(DJGPP_ROOT))

export PATH            := $(DJGPP_POSIX)/i586-pc-msdosdjgpp/bin:$(DJGPP_POSIX)/bin:$(PATH)
export GCC_EXEC_PREFIX := $(DJGPP_ROOT)/lib/gcc/
export DJDIR           := $(DJGPP_ROOT)/i586-pc-msdosdjgpp

CXX := $(DJGPP_POSIX)/bin/$(DJGPP_PREFIX)g++
CC  := $(DJGPP_POSIX)/bin/$(DJGPP_PREFIX)gcc
AR  := $(DJGPP_POSIX)/bin/$(DJGPP_PREFIX)ar

# Avertissements communs (repris des .cwMake)
CXX_WARN := -Wreturn-type -fexceptions -Werror=return-type \
	-pedantic -Wall -Wextra -Wcast-align -Wcast-qual -Wctor-dtor-privacy \
	-Wdisabled-optimization -Wformat=2 -Winit-self -Wlogical-op \
	-Wmissing-declarations -Wnoexcept -Woverloaded-virtual -Wredundant-decls \
	-Wshadow -Wsign-conversion -Wsign-promo -Wstrict-null-sentinel \
	-Wstrict-overflow=5 -Wswitch-default -Wundef -Wno-unused

LIBDIR := $(OUT)/lib
CPCLDR := $(OUT)/CPCLDR.EXE

.PHONY: all libs cpinti wrp ccpc-lib install clean config help \
	vm-image vm-put vm-get vm-trace vm-compare noyau-test qemu virtualbox pixels-test socle-test krnl ccpc ccpc-test ccpc-bench ccpc-dos
all: $(CPCLDR)
libs: krnl cpinti wrp ccpc-lib
krnl:   $(LIBDIR)/libkrnl.a
cpinti: $(LIBDIR)/libcpnti.a
wrp:    $(LIBDIR)/libwrp.a
ccpc-lib: $(LIBDIR)/libccpc.a

# =====================================================================
#  1. libkrnl.a : le noyau
# =====================================================================
CPC_DIR    := OS2.1/Cpcdos
KRNL_SRCS  := $(wildcard $(CPC_DIR)/Core/*.cpp $(CPC_DIR)/CpcdosCP/*.cpp $(CPC_DIR)/GUI/*.cpp $(CPC_DIR)/Network/*.cpp $(CPC_DIR)/Debug/*.cpp $(CPC_DIR)/Ecran/*.cpp)
KRNL_OBJS  := $(patsubst $(CPC_DIR)/%.cpp,$(OUT)/obj/krnl/%.o,$(KRNL_SRCS))
KRNL_FLAGS := -I $(CPC_DIR)/Include -I CCPC/include -I OS2.1/CPinti/include -idirafter build/djgpp/include \
	-std=c++17 -O2 -march=i486 -fwrapv -fno-exceptions -fno-rtti \
	-Wall -Wextra -Wshadow -Wcast-qual -Wsign-conversion -Wredundant-decls

$(OUT)/obj/krnl/%.o: $(CPC_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(KRNL_FLAGS) -MMD -MP -c $< -o $@

$(LIBDIR)/libkrnl.a: $(KRNL_OBJS) | $(LIBDIR)
	rm -f $@
	$(AR) rcs $@ $^

# =====================================================================
#  2. libcpnti.a : CPinti Core (C++)
#     Comme CWC : seuls les fichiers directement dans core/ debug/ fs/
#     io/ network/ (core/memoire/ n'en fait pas partie)
# =====================================================================
CPINTI_DIR  := OS2.1/CPinti
CPINTI_SRCS := $(foreach d,core debug fs io network,$(wildcard $(CPINTI_DIR)/$(d)/*.cpp))
CPINTI_ASMS := $(wildcard $(CPINTI_DIR)/core/*.S)
CPINTI_OBJS := $(patsubst $(CPINTI_DIR)/%.cpp,$(OUT)/obj/cpinti/%.o,$(CPINTI_SRCS)) \
	$(patsubst $(CPINTI_DIR)/%.S,$(OUT)/obj/cpinti/%.o,$(CPINTI_ASMS))
CPINTI_FLAGS := -I $(CPINTI_DIR)/include -I $(CPC_DIR)/Ecran -I build/djgpp/include \
	-std=c++11 -m32 -O0 -march=i486 -g3 $(CXX_WARN) -s -DNDEBUG

$(OUT)/obj/cpinti/%.o: $(CPINTI_DIR)/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(CPINTI_FLAGS) -MMD -MP -c $< -o $@

$(OUT)/obj/cpinti/%.o: $(CPINTI_DIR)/%.S
	@mkdir -p $(@D)
	$(CC) -march=i486 -c $< -o $@

$(LIBDIR)/libcpnti.a: $(CPINTI_OBJS) | $(LIBDIR)
	rm -f $@
	$(AR) rcs $@ $^

# =====================================================================
#  3. libwrp.a : wrapper CONTRIB
#     CWC archive tout le contenu de CONTRIB/obj/Debug : _CPC_WPR.o +
#     des objets precompiles versionnes (exemples, XE-Loader, mesatest).
#     On reproduit exactement ce contenu.
# =====================================================================
WRP_SRCS := CONTRIB/_CPC_WPR.cpp
WRP_OBJS := $(OUT)/obj/wrp/_CPC_WPR.o
WRP_PREBUILT := $(addprefix CONTRIB/obj/Debug/,ConvertUTF.o example1.o example2.o \
	example3.o example4.o ManagedAlloc.o MemoryModule.o mesatest.o)
WRP_FLAGS := -I CONTRIB/INCLUDE -I build/djgpp/include \
	-std=c++11 -m32 -O0 -march=i386 $(CXX_WARN) -s -DNDEBUG

$(OUT)/obj/wrp/%.o: CONTRIB/%.cpp
	@mkdir -p $(@D)
	$(CXX) $(WRP_FLAGS) -MMD -MP -c $< -o $@

$(LIBDIR)/libwrp.a: $(WRP_OBJS) $(WRP_PREBUILT) | $(LIBDIR)
	rm -f $@
	$(AR) rcs $@ $^

# libXE.a : XE-Loader precompile (le sous-module n'est pas construit ici)
$(LIBDIR)/libXE.a: CONTRIB/XE_Loader/Lib/DJ_Debug/libXE.a | $(LIBDIR)
	cp $< $@

# =====================================================================
#  4. libccpc.a : VM CpcdosC+, appelee par CpcdosCP/CCPC.cpp (ccpck.h)
# =====================================================================
CCPC_WARN     := -Wall -Wextra -Wpedantic -Wshadow
CCPC_LIB_SRCS := $(wildcard CCPC/src/compiler/*.c CCPC/src/vm/*.c CCPC/src/kernel/*.c)
CCPC_LIB_OBJS := $(patsubst CCPC/src/%.c,$(OUT)/obj/ccpc/%.o,$(CCPC_LIB_SRCS))

$(OUT)/obj/ccpc/%.o: CCPC/src/%.c
	@mkdir -p $(@D)
	$(CC) -std=gnu99 -O2 -march=i486 $(CCPC_WARN) -ICCPC/include -MMD -MP -c $< -o $@

$(LIBDIR)/libccpc.a: $(CCPC_LIB_OBJS) | $(LIBDIR)
	rm -f $@
	$(AR) rcs $@ $^

# =====================================================================
#  5. CPCLDR.EXE : edition de liens (build/Make_FB.cwMake)
# =====================================================================
# Bibliotheques precompilees du depot. Leur libc.a, leur libgcc.a... passent avant
# celles de DJGPP : elles vont ensemble
LINK_DIR  := build/FB/lib/dos
LINK_LIBS := -lkrnl -lcpnti -lccpc -lXE -lwrp -lpthread -lzip -lpng -lz -lwatt -lstdcxx \
	-lmesa -lOSMesa -lGLU -lstdc++ -lgcc -lc -lm
# make LINK_STRIP= : garder les symboles, pour deboguer (29 Mo au lieu de 10)
LINK_STRIP := -s
# Fonctions de la libc remplacees par CPinti
LINK_WRAP := $(foreach f,__gettimeofday gettimeofday select __dpmi_yield,-Wl,--wrap=$(f))

$(CPCLDR): $(LIBDIR)/libkrnl.a $(LIBDIR)/libcpnti.a $(LIBDIR)/libwrp.a $(LIBDIR)/libXE.a $(LIBDIR)/libccpc.a $(CPC_DIR)/cpcdos.ld
	$(CXX) -T $(CPC_DIR)/cpcdos.ld -L $(LIBDIR) -L $(LINK_DIR) $(LINK_WRAP) $(LINK_STRIP) \
		-Wl,--start-group $(LINK_LIBS) -Wl,--end-group -o $@
	@echo "==> $@"

$(LIBDIR):
	@mkdir -p $@

# =====================================================================
#  QEMU : Cpcdos sans VMware
#     L'image est une copie brute du .vmdk, qui n'est jamais modifie.
#     tools/fatimg.py y lit et ecrit sans la monter : fermer QEMU avant.
# =====================================================================
FATIMG := MSYS2_ARG_CONV_EXCL='/' '$(PYTHON)' tools/fatimg.py '$(VM_IMAGE)'

$(VM_IMAGE):
	@test -n '$(VMDK)' || { echo "!! Indiquez le disque VMware dans config.local.mk :"; \
		echo "   VMDK = C:/chemin/vers/disque.vmdk"; exit 1; }
	@mkdir -p $(@D)
	'$(QEMU_IMG)' convert -p -f vmdk -O raw '$(VMDK)' '$@.tmp'
	mv '$@.tmp' '$@'

vm-image:
	@test ! -e '$(VM_IMAGE)' || { echo "!! $(VM_IMAGE) existe deja : supprimez-la pour repartir du .vmdk"; exit 1; }
	@$(MAKE) --no-print-directory '$(VM_IMAGE)'

qemu: $(CPCLDR) | $(VM_IMAGE)
	$(FATIMG) put $(CPCLDR) /CPCDOS/CPCLDR.EXE
	'$(QEMU)' -name Cpcdos $(QEMU_FLAGS) $(QEMU_DISK)

# La machine a sa copie de l'image, faite la premiere fois. "preparer" d'abord : il
# refuse de continuer si la machine est allumee
VBOX := '$(PYTHON)' tools/vbox.py '$(VBOXMANAGE)' '$(VBOX_NAME)' '$(VBOX_FOLDER)'
virtualbox: $(CPCLDR) | $(VM_IMAGE)
	$(VBOX) preparer '$(VM_IMAGE)' $(VBOX_FLAGS)
	MSYS2_ARG_CONV_EXCL='/' '$(PYTHON)' tools/fatimg.py '$(VBOX_FOLDER)/$(VBOX_NAME)/cpcdos.img' put $(CPCLDR) /CPCDOS/CPCLDR.EXE
	$(VBOX) demarrer $(VBOX_TYPE)

vm-put: | $(VM_IMAGE)
	@test -n '$(SRC)' -a -n '$(DEST)' || { echo "!! make vm-put SRC=fichier DEST=/CPCDOS/..."; exit 1; }
	$(FATIMG) put '$(SRC)' '$(DEST)'

vm-get: | $(VM_IMAGE)
	@test -n '$(SRC)' -a -n '$(DEST)' || { echo "!! make vm-get SRC=/CPCDOS/... DEST=fichier"; exit 1; }
	$(FATIMG) get '$(SRC)' '$(DEST)'

vm-trace: $(CPCLDR) | $(VM_IMAGE)
	@test -n '$(SCRIPT)' || { echo "!! make vm-trace SCRIPT=fichier.CPC"; exit 1; }
	$(FATIMG) put $(CPCLDR) /CPCDOS/CPCLDR.EXE
	'$(PYTHON)' tools/vmtrace.py '$(VM_IMAGE)' '$(QEMU)' '$(OUT)/$(basename $(notdir $(firstword $(SCRIPT)))).trace' \
		$(SCRIPT) --timeout 90 --flags '$(QEMU_FLAGS)'

# BOOT=1 : avec tout le demarrage de KRNL.CPC
vm-compare: $(CPCLDR) | $(VM_IMAGE)
	@test -n '$(SCRIPT)' || { echo "!! make vm-compare SCRIPT=fichier.CPC"; exit 1; }
	'$(PYTHON)' CCPC/tests/engines.py '$(VM_IMAGE)' '$(QEMU)' '$(CPCLDR)' '$(OUT)/compare/$(basename $(notdir $(firstword $(SCRIPT))))' \
		$(if $(BOOT),--boot --timeout 90)$(if $(DESKTOP),--desktop --timeout 90) $(SCRIPT)

# Tous les scripts qui ont une trace de reference. NOMS="A0 G3" pour en choisir
noyau-test: $(CPCLDR) | $(VM_IMAGE)
	'$(PYTHON)' CCPC/tests/noyau.py '$(VM_IMAGE)' '$(QEMU)' '$(CPCLDR)' '$(OUT)/compare' $(NOMS)

# =====================================================================
#  Programmes de test DOS autonomes, lances dans QEMU sans Cpcdos
#     pixels : boucles de pixels, C = assembleur = resultats de reference
#     socle  : chaines C++ du noyau
# =====================================================================
$(OUT)/tests/PIXELS.EXE: $(CPINTI_DIR)/tests/pixels.cpp $(OUT)/obj/cpinti/core/pixels.o $(OUT)/obj/cpinti/core/pixels_asm.o
$(OUT)/tests/SOCLE.EXE: $(CPC_DIR)/tests/socle.cpp $(OUT)/obj/krnl/Core/chaine.o
$(OUT)/tests/%.EXE: $(CPC_DIR)/tests/essais.h
	@mkdir -p $(@D)
	$(CXX) $(KRNL_FLAGS) -std=gnu++17 -I $(CPC_DIR)/tests $(filter-out %.h,$^) -s -o $@

pixels-test: $(OUT)/tests/PIXELS.EXE | $(VM_IMAGE)
	'$(PYTHON)' tools/dosrun.py '$(VM_IMAGE)' '$(QEMU)' $< $(PIXELS_ARGS)

socle-test: $(OUT)/tests/SOCLE.EXE | $(VM_IMAGE)
	'$(PYTHON)' tools/dosrun.py '$(VM_IMAGE)' '$(QEMU)' $<

# =====================================================================
#  CCPC : compilateur CpcdosC+, version pour ce PC (analyse et VM)
#     GCC_EXEC_PREFIX vise DJGPP : a retirer pour le gcc de la machine
# =====================================================================
CCPC      := $(OUT)/ccpc/ccpc.exe
CCPC_DOS  := $(OUT)/ccpc/dos/CCPC.EXE
CCPC_SRCS := $(wildcard CCPC/src/compiler/*.c CCPC/src/vm/*.c CCPC/src/tools/*.c)
CCPC_HDRS := $(wildcard CCPC/include/*.h CCPC/src/compiler/*.h CCPC/src/vm/*.h) CCPC/src/compiler/commands.def

$(CCPC): $(CCPC_SRCS) $(CCPC_HDRS)
	@mkdir -p $(@D)
	env -u GCC_EXEC_PREFIX TMP='$(OUT_ABS)/ccpc' TEMP='$(OUT_ABS)/ccpc' PATH='$(call posix,$(dir $(HOSTCC)))':"$$PATH" '$(HOSTCC)' -std=c99 -O2 -g \
		$(CCPC_WARN) -ICCPC/include $(CCPC_SRCS) -o $@

$(CCPC_DOS): $(CCPC_SRCS) $(CCPC_HDRS)
	@mkdir -p $(@D)
	$(DJGPP_POSIX)/bin/$(DJGPP_PREFIX)gcc -std=gnu99 -O2 -march=i586 $(CCPC_WARN) -ICCPC/include $(CCPC_SRCS) -lm -o $@

ccpc: $(CCPC)
ccpc-test: $(CCPC)
	'$(PYTHON)' CCPC/tests/run.py $(CCPC)
	'$(PYTHON)' CCPC/tests/vmtest.py $(CCPC)
ccpc-bench: $(CCPC)
	@for b in BOUCLE APPEL CALCUL BLOCS; do for m in '' --exact; do \
		echo "$$b $$m"; $(CCPC) run -q --stats $$m --root CCPC/bench $$b.CPC; done; done
ccpc-dos: $(CCPC_DOS)

# =====================================================================
#  Utilitaires
# =====================================================================
install: $(CPCLDR)
	@test -d '$(call posix,$(INSTALL_DIR))' || { echo "!! Dossier introuvable : $(INSTALL_DIR)"; \
		echo "   Indiquez le dossier CPCDOS existant de la VM : make install INSTALL_DIR=X:/CPCDOS"; exit 1; }
	cp $(CPCLDR) '$(call posix,$(INSTALL_DIR))/CPCLDR.EXE'
	@echo "==> $(INSTALL_DIR)/CPCLDR.EXE"

clean:
	rm -rf $(OUT)

config:
	@echo "ROOT        = $(ROOT)"
	@echo "DJGPP_ROOT  = $(DJGPP_ROOT)"
	@echo "CXX         = $(CXX)"
	@echo "OUT         = $(OUT_ABS)"
	@echo "INSTALL_DIR = $(INSTALL_DIR)"
	@test -x '$(CXX)' || test -x '$(CXX).exe' || echo "!! g++ DJGPP introuvable : verifiez DJGPP_ROOT"

help:
	@sed -n '2,36p' Makefile

-include $(KRNL_OBJS:.o=.d) $(CPINTI_OBJS:.o=.d) $(WRP_OBJS:.o=.d) $(CCPC_LIB_OBJS:.o=.d)
