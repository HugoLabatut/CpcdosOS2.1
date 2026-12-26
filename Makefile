# =====================================================================
#  Build Cpcdos OS2.1 : GNU Make, remplace la chaine CWC (.cwMake)
#
#    make               construit out/CPCLDR.EXE
#    make LEGACY=0      sans l'ancien interpreteur CpcdosC+
#    make libs          construit seulement les 4 bibliotheques
#    make install       copie CPCLDR.EXE dans $(INSTALL_DIR) (bin/ par defaut)
#    make clean         supprime out/
#    make config        affiche la configuration detectee
#
#    make qemu          lance Cpcdos dans QEMU avec le CPCLDR.EXE construit
#    make vm-image      cree l'image QEMU depuis le disque VMware (VMDK=...)
#    make vm-put SRC=fichier DEST=/CPCDOS/...    copie vers l'image (vm-get : inverse)
#    make vm-trace SCRIPT=x.CPC                  execute un script sous trace
#    make vm-compare SCRIPT=x.CPC                compare les moteurs LEGACY et VM
#
#    make pixels-test   verifie les boucles de pixels (FreeBASIC = C = assembleur)
#
#    make ccpc          construit le compilateur CCPC pour ce PC
#    make ccpc-test     construit et teste CCPC
#    make ccpc-bench    mesure la VM sur CCPC/bench
#    make ccpc-dos      construit CCPC pour DOS (DJGPP)
#
#  Configuration : config.mk (valeurs par defaut), config.local.mk (votre machine)
#
#  Etapes (identiques aux .cwMake) :
#    1. libcpc.a    FreeBASIC  OS2.1/Cpcdos         (OS2.1/Cpcdos/ARGS.CFG)
#    2. libcpnti.a  C++ DJGPP  OS2.1/CPinti         (core debug fs io network)
#    3. libwrp.a    C++ DJGPP  CONTRIB/_CPC_WPR.cpp + objets precompiles
#    4. libccpc.a   C DJGPP    CCPC/src             (VM CpcdosC+ du noyau)
#    5. CPCLDR.EXE  edition de liens FreeBASIC       (build/FB/ARGS.CFG)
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

.PHONY: all libs cpc cpinti wrp ccpc-lib install clean config help \
	vm-image vm-put vm-get vm-trace vm-compare qemu pixels-test ccpc ccpc-test ccpc-bench ccpc-dos
all: $(CPCLDR)
libs: cpc cpinti wrp ccpc-lib
cpc:    $(LIBDIR)/libcpc.a
cpinti: $(LIBDIR)/libcpnti.a
wrp:    $(LIBDIR)/libwrp.a
ccpc-lib: $(LIBDIR)/libccpc.a

# Retire -x (sortie) et -R/-RR (conservation des .asm a cote des sources)
# d'un fichier d'arguments FreeBASIC, pour sortir dans $(OUT) sans polluer l'arbre
define fb_cfg
	@mkdir -p $(dir $(2))
	awk '{ if ($$1 == "-x") next; o = ""; for (i = 1; i <= NF; i++) if ($$i != "-R" && $$i != "-RR") o = o (o == "" ? "" : " ") $$i; print o }' '$(1)' > '$(2)'
endef

# =====================================================================
#  1. libcpc.a : noyau FreeBASIC
# =====================================================================
CPC_DIR  := OS2.1/Cpcdos
CPC_SRCS := $(wildcard $(CPC_DIR)/*/*.bas $(CPC_DIR)/*/*.BAS $(CPC_DIR)/Include/*.bi)

# Memoire de LEGACY : le changer reconstruit libcpc.a
CPC_OPTS := $(OUT)/cfg/legacy.$(LEGACY)
$(CPC_OPTS):
	@mkdir -p $(@D)
	rm -f $(OUT)/cfg/legacy.*
	touch $@

$(LIBDIR)/libcpc.a: $(CPC_SRCS) $(CPC_DIR)/ARGS.CFG $(CPC_OPTS) | $(LIBDIR)
	$(call fb_cfg,$(CPC_DIR)/ARGS.CFG,$(OUT)/cfg/cpc.cfg)
	cd $(CPC_DIR) && '$(FBC)' -target dos -p FB/lib/dos/ -d CCP_LEGACY=$(LEGACY) @'$(OUT_ABS)/cfg/cpc.cfg' -x '$(OUT_ABS)/lib/libcpc.a'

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
CPINTI_FLAGS := -I $(CPINTI_DIR)/include -I build/djgpp/include \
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
#  4. libccpc.a : VM CpcdosC+, appelee par CpcdosCP.bas (CCPC.bi)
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
LINK_LIBS := -l stdc++ -l cpnti -l ccpc -l XE -l pthread -l zip -l fbgfx -l png -l z -l watt

$(CPCLDR): $(LIBDIR)/libcpc.a $(LIBDIR)/libcpnti.a $(LIBDIR)/libwrp.a $(LIBDIR)/libXE.a \
		$(LIBDIR)/libccpc.a build/FB/ARGS.CFG build/FB/__FB__PE_CpcdosOSx_INIT___CPCDOS_INIT_1.BAS
	$(call fb_cfg,build/FB/ARGS.CFG,$(OUT)/cfg/link.cfg)
	cd build && '$(FBC)' -target dos -v -p '$(OUT_ABS)/lib' -p FB/lib/dos/ $(LINK_LIBS) \
		@'$(OUT_ABS)/cfg/link.cfg' -x '$(OUT_ABS)/CPCLDR.EXE'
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

# =====================================================================
#  Test des boucles de pixels : FreeBASIC d'origine = C = assembleur
#     Lance dans QEMU un programme DOS autonome, sans Cpcdos
# =====================================================================
PIXELS_TEST := $(OUT)/tests/PIXELS.EXE
PIXELS_OBJS := $(OUT)/obj/cpinti/core/pixels.o $(OUT)/obj/cpinti/core/pixels_asm.o

$(PIXELS_TEST): $(CPINTI_DIR)/tests/pixels.bas $(CPC_DIR)/Include/pixels.bi $(PIXELS_OBJS)
	@mkdir -p $(@D)
	cd build && '$(FBC)' -target dos -lang fb -O 0 -arch 486 -gen gas -exx -p FB/lib/dos/ \
		../$(CPINTI_DIR)/tests/pixels.bas -o '$(OUT_ABS)/tests/pixels.o' $(addprefix '$(ROOT)'/,$(PIXELS_OBJS)) -x '$(OUT_ABS)/tests/PIXELS.EXE'

pixels-test: $(PIXELS_TEST) | $(VM_IMAGE)
	'$(PYTHON)' tools/dosrun.py '$(VM_IMAGE)' '$(QEMU)' $(PIXELS_TEST) $(PIXELS_ARGS)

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
	@echo "FBC         = $(FBC)"
	@echo "CXX         = $(CXX)"
	@echo "OUT         = $(OUT_ABS)"
	@echo "INSTALL_DIR = $(INSTALL_DIR)"
	@test -x '$(CXX)' || test -x '$(CXX).exe' || echo "!! g++ DJGPP introuvable : verifiez DJGPP_ROOT"
	@test -f '$(FBC)' || echo "!! fbc introuvable : verifiez FBC / DJGPP_ROOT"

help:
	@sed -n '2,29p' Makefile

-include $(CPINTI_OBJS:.o=.d) $(WRP_OBJS:.o=.d) $(CCPC_LIB_OBJS:.o=.d)
