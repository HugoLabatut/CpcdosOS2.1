# Portage du noyau : du FreeBASIC au C++

Le noyau était écrit en FreeBASIC. Il a été réécrit en C++, C et assembleur, module par module, avec un noyau qui démarre à chaque étape. Le portage est terminé : `fbc` et sa bibliothèque ne sont plus utilisés.

## Avancement

| Étape | Contenu | État |
|---|---|---|
| 1 | Socle C++ (chaînes, journal, erreurs) et `cpu` | fait |
| 2 | Modules isolés : `bios_apm`, `ErrAvt`, `UTF8`, `bitm_dec` (PNG, JPEG), `Reseau`, `RES_Thrd` | fait |
| 3 | Graphisme, dossier `Ecran` : gfxlib remplacée (modes VESA, images, souris, clavier) | fait |
| 4 | Cœur : `Memory`, `System`, `console`, `Cpcdos`, `Loader`, `loadscr`, `wrapper`, `debug` | fait |
| 5 | Interface graphique : `SCI`, `GUI`, `OBJ_*`, et `instance` | fait |
| 6 | Commandes CpcdosC+ (`CMD_*`, `CCP_*`), appelées directement par la VM CCPC | fait |
| 7 | Édition de liens avec `g++`, suppression de `fbc` et de `LEGACY.bas` | fait |

## Défauts connus, à corriger

Vus dans VirtualBox 7.0.12 (`make virtualbox`) le 2026-12-27, causes non cherchées :

- La souris est saccadée dans l'interface graphique. Vu avec le noyau de l'étape 6 ; l'étape 7 ne coupe plus les interruptions pendant les sections critiques, ce qui peut changer les choses : à revoir.
- L'interface graphique a parfois des bugs d'affichage.
- Au démarrage, les messages de la console et l'invite ` > ` manquent souvent jusqu'à la première touche Entrée. Hypothèse : l'écran est effacé juste après leur affichage.

## Le socle

| Fichier | Rôle |
|---|---|
| `Include/chaine.h`, `Core/chaine.cpp` | `Chaine` et `ChaineFB` : les chaînes du noyau, avec les règles des `String` de FreeBASIC |
| `Include/noyau.h`, `Core/noyau.cpp` | `noyau()`, `journal()`, langue, variables CC+, sections critiques, pauses, fichiers et dossiers |
| `Ecran/` | Écran, images, tracés, texte, souris, clavier et interruptions (voir les étapes 3 et 7) |
| `Core/serie.cpp` | Ports COM1 à COM4 |
| `Core/principal.cpp`, `cpcdos.ld` | `main()` et le script d'édition de liens |
| `Include/types.h` | Types du noyau (`__Noyau_Cpcdos_OSx__`, `_cpuid_`, …) |
| `Include/cpinti_noyau.h` | Fonctions de CPinti utiles au noyau. Ses propres en-têtes définissent des macros incompatibles : ne pas les inclure |
| `Include/valeurs.h` | `valeurs_initiales()` et `liberer()` : valeurs de départ de chaque type et libération de ses chaînes |
| `Core/instance.cpp` | La variable `CPCDOS_INSTANCE`, son initialisation et sa fermeture (messages, arrêt de l'alimentation) |
| `tests/socle.cpp`, `tests/essais.h` | `make socle-test` : `Chaine` sur des cas choisis et 20 000 tirages |

Ajouter un champ avec une valeur de départ : le déclarer dans `types.h` et l'écrire dans `valeurs.h`. Une chaîne ajoutée à un type s'y libère aussi. Les tableaux venus du FreeBASIC ne commençaient pas tous à 0 ; un commentaire le dit, et en C++ le premier indice est 0.

### Pièges connus

- Un commentaire `//` qui finit par `\` avale la ligne suivante (`/!\ ATTENTION /!\`).
- FreeBASIC garde les divisions intermédiaires sur 80 bits : utiliser `long double` quand le résultat choisit un pixel.
- Les clés (`_CLE_`) font 36 bits et sont stockées dans un `double` : `Chaine::hexa`, `binaire` et `valeur` ont une version 64 bits. Ne jamais les convertir en `uint32_t`.
- Dans les scripts et quelques champs, vrai vaut -1, comme en FreeBASIC.
- `UCase` et `LCase` de FreeBASIC abîment les octets 128 à 255 (accents, UTF-8) : la bibliothèque lit avant le début de sa table. `Chaine` laisse ces octets intacts.
- `RTrim` retire aussi les octets nuls en fin de chaîne.
- La structure donnée à un thread doit vivre plus longtemps que la fonction qui le crée : allocation, jamais une variable locale.
- libpng sort par `longjmp` : aucune `Chaine` vivante pendant un appel à libpng, son destructeur ne serait pas appelé.
- Le contrôle des bornes de FreeBASIC (`-exx`) n'existe pas en C++ : tester les tailles, les indices et les pointeurs.
- Les accents déjà perdus dans les textes d'`ErrAvt` (caractère U+FFFD) sont gardés tels quels.
- `Kill` rend un code d'erreur (0 : réussi), `fichier_supprimer` rend vrai en cas de réussite.
- `DEBUG` modifie son argument (il retire `E: `, `W: `…) : `journal` lui donne une copie.

## Comment chaque étape a été vérifiée

Les sections qui suivent décrivent l'état du code au moment de chaque étape.

`objcopy --redefine-sym` renomme les fonctions de l'ancien `.o`. Un petit programme DOS peut alors contenir les deux versions, remplacer `DEBUG` par un enregistreur, puis comparer l'état du noyau et les messages. `tools/dosrun.py` le lance dans QEMU.

`cpu` a été vérifié ainsi sur 486, Pentium, Pentium II et III, Athlon, Phenom, EPYC, qemu32 et le processeur du PC. `cpu.cpp` garde volontairement les choix d'origine, y compris les bits douteux (`_sse4` lit SSSE3, `_rdtscp` lit OSXSAVE, `_PageSizeExtension36bits` affiche `_psn`).

### Étape 2

| Module | Comparaison avec le FreeBASIC |
|---|---|
| `ErrAvt`, `UTF8`, `bios_apm` | 6 602 essais, aucune différence |
| `Reseau`, `RES_Thrd` | 48 000 essais sur de faux sockets, aucune différence ; puis ping, téléchargement HTTP et Telnet dans QEMU |
| `bitm_dec`, `jpeg` | 548 essais en 16 et 32 bits (en 24 bits, gfxlib refuse de créer l'image, comme avant), plus 494 essais de flou et d'enregistrement PNG : aucune différence |
| Fichiers abîmés | 5 images différentes sur 4 183 essais ; l'ancien code échouait 101 fois, le nouveau jamais |

La comparaison des JPEG utilise une variante de `jpeg.cpp` qui reproduit le défaut de couleur ci-dessous.

Corrections faites pendant le portage :

- JPEG : l'ancien décodeur lisait la mauvaise table de quantification pour les couleurs, et toutes les images étaient délavées. L'écart moyen avec un décodeur de référence (Pillow) passe de 12,1 à 0,4 sur 255.
- JPEG et PNG en niveaux de gris : image abîmée.
- PNG à 16 bits par couleur : écriture après la fin de la mémoire de l'image.
- Fichiers image abîmés : une erreur au lieu d'un plantage.
- Serveur Telnet : son démarrage écrasait les paramètres du thread de sa console.
- Threads réseau en pause : ils laissent le processeur aux autres.

Restent comme avant : les PNG à palette ne sont pas pris en charge.

### Étape 3

`Ecran/` remplace gfxlib, qui n'est plus liée au noyau. Le FreeBASIC restant garde `Put`, `Line`, `ScreenRes`… : le module fournit les mêmes fonctions `fb_Gfx*` et `fb_hPut*`. `ecran.h` présente chaque fichier. Un module porté en C++ peut appeler ces fonctions directement.

| Comparaison avec gfxlib 1.07.1 | Résultat |
|---|---|
| 32 000 opérations tirées au sort (images, tracés, texte, pages, `View`) en 8, 16 et 32 bits, avec et sans MMX | mêmes images, sauf les écarts ci-dessous |
| 18 modes photographiés dans QEMU : VESA linéaire, VESA par fenêtre, VGA, de 1 à 32 bits, curseur compris | 15 identiques au pixel près, 3 volontairement différents |
| Événements de la souris et du clavier | identiques |
| Console et bureau hexac | identiques au pixel près |

Écarts :

- Une ligne oblique coupée par le bord de l'écran perdait parfois son dernier pixel (3 lignes sur 1 000) : il est dessiné.
- `Put` avec `Add` en 16 bits : au plus 1 niveau d'écart sur un canal.
- Conversion d'une ligne RVBA 32 bits (`ImageConvertRow`) : gfxlib mélangeait le vert et la transparence.
- Écran de 640x350, 320x240, 512x384… : quand la carte n'a pas ce mode, l'image est au centre d'un mode VESA plus grand. gfxlib passait par le mode X ou les modes EGA, ou échouait.
- Une carte vidéo sans VESA n'a plus que le mode 320x200 en 256 couleurs.

Limites : les polices d'image de `Draw String`, `Palette`, `Circle`, `Paint`, `Window` et `BLoad`, que le noyau n'utilise pas, n'existent plus. Un appel ne passera pas l'édition de liens.

Pièges :

- L'image part vers la carte pendant l'interruption d'horloge : rien de ce qu'elle utilise ne doit appeler la bibliothèque C, et tout doit être verrouillé en mémoire (`verrouiller_tout`).
- `ScreenInfo` sans nom de pilote reçoit une chaîne temporaire constante : `fb_hStrDelTemp` le dit, et il ne faut alors rien y écrire.
- `SET FBGFX="VESA banked"` avant `CPCLDR.EXE` force le mode par fenêtre, pour le tester.

### Étape 4

`Memory`, `System`, `Cpcdos`, `console`, `Loader`, `loadscr`, `wrapper` et `debug` : l'ancien noyau et le nouveau ont été lancés côte à côte dans QEMU.

| Vérification | Résultat |
|---|---|
| Console : frappe, historique, `sys/`, `rep/`, démarrage d'un OS | identique, hors horloge, charge du processeur et taille de `CPCLDR.EXE` |
| Fichiers, dossiers et ZIP : arborescence relue dans l'image disque | mêmes fichiers, mêmes octets |
| Disques : lettres, tailles, numéro de série, nom, système de fichiers | identique |
| Bureau hexac en 24 et 32 bits | identique au pixel près, hors horloge |
| Bureau MyOS en 32 bits : fenêtre déplacée, explorateur, boîte de message | identique au pixel près |
| `Chaine` (`make socle-test`) | 740 260 essais, aucune différence |

Corrections :

- Les bureaux hexac et MyOS fonctionnent en 16 bits. Les pixels transparents des PNG, du curseur et des lettres y prennent la couleur transparente (magenta) : pas de demi-transparence.
- Écrire un fichier dans un dossier absent arrêtait le noyau : la commande rend maintenant ERR_053.
- `Capture_bitmap` écrivait une ligne et une colonne après la fin de l'image (fonction que rien n'appelle).

Retirés de `loader` : `Mon_Thread1` à `3`, `Test_MT` et `DUMP_PG`, des essais qui n'étaient plus appelés.

Pour tester le réseau dans QEMU sans rien installer : carte `-nic user,model=pcnet`, `PROTMAN.DOS`, `PCNTND.DOS` et `DIS_PKT.DOS` (dans `bin/DRIVERS/NETWORK`) chargés par `FDCONFIG.SYS`, `NETBIND.COM` dans `FDAUTO.BAT`, et l'adresse 10.0.2.15 dans `WATTCP.CFG`.

### Étape 5

`SCI`, `GUI`, les neuf `OBJ_*` et `instance` : il ne reste du FreeBASIC que dans `CpcdosCP`. Le noyau de l'étape 4 et le nouveau ont été lancés côte à côte dans QEMU, avec les mêmes gestes.

| Vérification | Résultat |
|---|---|
| Bureau hexac | identique au pixel près, hors horloge |
| Bureau MyOS en 1024x768 32 bits : fenêtre déplacée, boîte de message, zone de texte, cases à cocher | 7 captures identiques |
| Le même en 800x600, 16 et 24 bits | identique, hors clignotement du curseur de texte |
| Explorateur, barre de progression, liste | identiques |
| Images redimensionnées, effets, lettres (`make pixels-test`) | 6 981 comparaisons, aucune différence |
| Fichiers et ZIP, téléchargement HTTP, Telnet, `make vm-compare` | identiques |

Des boîtes de message transparentes empilées donnent deux images possibles, à 7 pixels et 1 niveau de couleur près, selon l'instant du clic. L'ancien noyau fait de même.

Corrections :

- Arrêt du noyau : les derniers messages affichaient `<FORMAT ERR>` à la place de la date.
- Un fond d'écran en mosaïque sans image ne peut plus bloquer le noyau.
- `cpc_create_viewport` laissait une section critique ouverte en cas d'erreur.
- Erreurs venues du portage de l'étape 4, dues à `Function = valeur`, qui en FreeBASIC ne quitte pas la fonction : le démarrage sans interface graphique et le flou du fond d'écran s'arrêtaient trop tôt.

### Étape 6

`CpcdosCP` : les commandes (`CMD_*`, `CCP_CMD`), les objets (`CCP_IUG`), les threads, les services et le pont avec la VM. Il ne reste en FreeBASIC que `LEGACY.bas` et le programme principal de `build/FB`.

- `Include/commande.h` : contexte d'une commande (`CommandeCCP`), libéré tout seul à la fin.
- `CCP_CMD.cpp` : une seule table, `COMMANDES[]` (nom français, nom anglais, méthode).
- La VM donne la commande déjà découpée (`ccpc_h_command`) et le noyau l'exécute par son numéro : elle ne repasse plus par `CpcdosCP_SHELL`. L'interface est dans `CCPC/include/ccpck.h`, lu par le C et par le C++.
- `Core/calcul.cpp` : fonctions mathématiques, sur le coprocesseur comme en FreeBASIC.

Le noyau de l'étape 5 et le nouveau ont exécuté les mêmes scripts dans QEMU, avec `SYS/ /DEBUG = 2` ; leurs journaux ont été comparés ligne à ligne.

| Vérification | Résultat |
|---|---|
| Aide de toutes les commandes (`aide/`, `help/`) | 8 080 lignes, identiques |
| Toutes les variables et fonctions `CPC.*` | 8 224 lignes, identiques, hors casse d'un nom de variable |
| Les autres commandes, avec la VM puis avec `LEGACY` | identiques, hors corrections ci-dessous |
| Traces du langage : `V5`, `V8`, `X1`, `G2`, `H0` | identiques |
| Bureaux hexac et MyOS (16, 24 et 32 bits), explorateur, barre de progression, liste | identiques, hors horloge et clignotement du curseur |
| Ping, téléchargement HTTP, Telnet | identiques |
| `make LEGACY=0` | démarre, bureau MyOS identique |
| Processeur 486 | démarre jusqu'à la console |

Vitesse : `colorf/` est environ 30 % plus rapide ; `loc/` et `txt/` n'ont pas changé de façon mesurable. Un appel de fonction `CPC.*` passe d'environ 4,3 à 5,2 µs.

Corrections :

- `write/` remplace un fichier qui existe déjà. Un fichier vide est vraiment vide (il recevait un octet nul), et un disque plein donne une erreur.
- `rename/` signale un échec, ne remplace pas un autre fichier, et accepte un chemin complet comme nouveau nom.
- `decompress/` extrait tout en une fois et crée le dossier de destination.
- `sys/ /debug /server:tcp` écrivait après la fin d'un tableau et arrêtait le noyau.
- Threads : leurs paramètres pouvaient être libérés avant d'être lus.
- `CCP_Verifier_Syntaxe` laissait une section critique ouverte en cas d'erreur.
- L'indicateur UTF-8 ou UTF-16 en début de ligne est reconnu.

Différence visible : une variable remplie par `@#nom` garde la casse écrite dans le script, au lieu de passer en majuscules dans le journal. Les noms ne tiennent pas compte de la casse.

### Étape 7

`CPCLDR.EXE` est lié par `g++`, sans `fbc` ni bibliothèque FreeBASIC. `LEGACY.bas`, les `.bi`, `ARGS.CFG` et le programme principal de `build/FB` sont supprimés. Le fichier passe de 29 à 9,5 Mo, car il ne contient plus les symboles de débogage (`make LINK_STRIP=` les garde).

| Remplacé | Par |
|---|---|
| Types produits depuis les `.bi` | `Include/types.h`, `Include/valeurs.h`, à modifier directement |
| `main` de FreeBASIC | `Core/principal.cpp` |
| Clavier, attente (`Inkey`, `Sleep`) | `Ecran/clavier.cpp` |
| Texte (`Print`, `Locate`, `Color`…) | `Ecran/console.cpp` |
| `Open Com` | `Core/serie.cpp` |
| Installation des interruptions | `Ecran/interruptions.cpp` |
| Fichiers, dossiers, `Shell`, `Rnd` | `Core/noyau.cpp` |
| Script d'édition de liens | `cpcdos.ld` : celui de DJGPP, avec les constructeurs prioritaires en premier |

Les bibliothèques précompilées viennent toujours de `build/FB/lib/dos` : libpng, Watt-32, Mesa… et la `libc.a` qui va avec. Le reste de `build/FB` ne sert plus à la construction, ni les fichiers `.cwMake` et `LIBcpc.a`.

L'ancien interpréteur ne peut plus servir de comparaison : ses traces sont gardées dans `CCPC/tests/noyau`, et `make noyau-test` rejoue ces 17 scripts.

| Comparaison avec le noyau de l'étape 6 | Résultat |
|---|---|
| Aide, fonctions `CPC.*`, autres commandes (journaux) | identiques, hors corrections ci-dessous |
| Bureau MyOS en 1024x768 32 bits et 800x600 16 bits, bureau hexac, explorateur, barre de progression, liste | identiques au pixel près, hors horloge |
| Copie de fichiers et ZIP, téléchargement HTTP, Telnet | identiques |
| Port série, dans les deux sens | fonctionne |
| VirtualBox | démarre jusqu'au bureau MyOS |
| `make noyau-test` | 17 scripts sur 17 : mêmes événements que les références, dont 4 ont été reprises pour tenir compte des corrections et du retrait de `LEGACY` (`A4`, `A5`, `C0`, `H0`) |
| `make socle-test`, `make pixels-test` | aucune erreur ; les anciennes versions FreeBASIC de ces tests sont passées une dernière fois avant leur retrait |
| Processeur 486 | démarre jusqu'à la console |

Corrections :

- Une section critique ne coupe plus les interruptions : elle bloque seulement le changement de thread. Une attente dans une section critique ne finissait jamais, défaut que la bibliothèque FreeBASIC cachait en rétablissant les interruptions à chaque appel.
- Pendant le script de démarrage, `dir/` s'arrêtait au premier fichier quand les suivants avaient l'attribut « archive ».
- Port série : les espaces reçus étaient perdus.
- `/C()` : une division par zéro donnait un nombre faux dans la suite du calcul (défaut de l'étape 6).
