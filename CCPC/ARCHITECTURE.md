# CCPC — Compilateur CpcdosC+ et VM en C

> Projet Hexac Jupiter : environnements legacy Cpcdos.
> Cible : noyau **Cpcdos OS2.1** (FreeDOS, DJGPP, i386 32 bits).
> Sortie : **bytecode et VM en C (l'assembleur a été essayé puis écarté, §7)**.
> Exigence : les ~5 600 lignes de scripts `.CPC` de `bin/` doivent compiler et s'exécuter **à l'identique**.

Le nom « CCPC » évite la confusion avec `SPinti-Software/cpcc`, le front-end OCaml expérimental.

---

## 1. Pourquoi l'interpréteur actuel est lent

Observations faites dans `OS2.1/Cpcdos/CpcdosCP/` avant le projet (révision `0fc65401`) ; le code a été découpé depuis (§10.2).

| Problème | Où | Coût |
|---|---|---|
| Une seule fonction, `CpcdosCP_SHELL()`, d'environ 23 000 lignes, réentrée pour **chaque ligne** | `CpcdosCP.bas:236` | Aucun parsing n'est mis en cache. Chaque ligne est reparsée à chaque exécution, boucles `GOTO/` comprises. |
| Reconnaissance des commandes par `Instr(Ucase(...))`, avec plus de 1 000 `Instr` et plus de 1 000 `Ucase`/`Mid` | partout | O(longueur × nombre de commandes) par ligne, plus des allocations de chaînes. |
| Substitution `%var%` **textuelle** avant le parsing | `Services.bas:1645` (`CCP_Rempl_VAR`) | Une copie et un rescan complet de la ligne pour chaque variable. |
| Variables rangées dans des tableaux linéaires par niveau (1 à 5), avec une clé `Bin(kernel)&Bin(OS)&…&"<-"&NOM` recalculée à chaque accès | `Services.bas:1871-2420` | Une recherche **linéaire** et la construction d'une chaîne à chaque lecture ou écriture. |
| Appel de fonction `/F:nom(...)` | `Services.bas:1185` (`CCP_Function`) | Recherche par `Instr` dans 256 noms, puis **relecture complète du fichier source sur disque** (`EXE/ fichier /FN:`) et rescan jusqu'à la fonction. |
| `IF/` géré par une pile d'états dans la boucle de lecture, `GOTO/` par une table de 32 labels reconstruite à chaque `EXE/` | `CpcdosCP.bas:13090+` | Rescan du fichier. |
| Calcul `/C(...)` : suppression des espaces caractère par caractère, puis découpage en chaînes | `Services.bas:1297` | Allocations quadratiques. |

**Conclusion :** l'essentiel du gain viendra de l'**algorithmique** (parser une seule fois, résoudre les noms à la compilation, utiliser des tables de hachage) et non du langage d'implémentation. La phase 5 l'a confirmé : l'assembleur n'ajoutait presque rien (§7).

---

## 2. Vue d'ensemble

```
            .CPC (texte, FR/EN)
                   │
   ┌───────────────▼────────────────┐
   │ ccpc_lex     Lexer ligne/token │  C99
   │ ccpc_parse   Parser → AST      │  table de commandes générée (§4)
   │ ccpc_sema    Résolution noms,  │  labels, fonctions, niveaux
   │              détection dynam.  │
   │ ccpc_emit    AST → bytecode    │
   └───────────────┬────────────────┘
                   │ .CPB (cache disque, §6)  ou  en mémoire
   ┌───────────────▼────────────────┐
   │ ccpvm        VM à pile         │  C99
   │  ├ vars      tables de hachage │
   │  ├ str       chaînes ref-count │
   │  ├ eval      repli dynamique   │  (§5.3)
   │  └ sys       SYSCALL → noyau   │
   └───────────────┬────────────────┘
                   │  ABI C (cdecl)
   ┌───────────────▼────────────────┐
   │ Noyau Cpcdos OS2.1 (FreeBASIC) │  GUI, fichiers, réseau, CPinti
   │  Include/CCPC.bi  (Declare)    │
   └────────────────────────────────┘
```

Il y a deux modes d'utilisation :

- **AOT** : `ccpc.exe` compile `bin/**/*.CPC` en `.CPB` au build ou à l'installation.
- **À la volée** : `EXE/ fichier.CPC` compile en mémoire, puis met en cache, si le `.CPB` est absent ou périmé. La console interactive compile chaque ligne saisie en un mini-chunk.

---

## 3. Le langage tel qu'il est réellement implémenté

Ces éléments ont été relevés dans le code et dans les scripts de `bin/`. Ils constituent le contrat de compatibilité.

- **Lignes** : une instruction par ligne. Les espaces et tabulations en tête sont ignorés. Une ligne de moins de 3 caractères est ignorée.
- **Commentaires** : `REM/`, `// `, `///`, `' `, `''`.
- **Commandes** : `MOT/` insensible à la casse, avec un alias français et un alias anglais (`FIX/`=`SET/`, `SI/`=`IF/`, `ALLER/`=`GOTO/`, `FENETRE/`=`WINDOW/`…). Il y en a 54 au total (`_INIT_CpcdosCP_CMD`, `CpcdosCP.bas:96`).
- **Sous-commandes et options** : `SYS/ /SCREEN 19`, `CCP/ /LANG = FR`, `SYS/ /DEBUG /COM /INIT`.
- **Variables** : `SET/ NOM = valeur`, lues par `%NOM%`. Les noms peuvent contenir des points (`CPC_SYS.IO.COPY_GUI.SRC`) et sont stockés en **majuscules**. Il y a 5 niveaux : 1 fonction, 2 application, 3 utilisateur, 4 OS, 5 kernel. Le niveau se règle par `ccp/ /set.level = n` ou par `: LEVEL(n)` dans `Declare/`. Chaque variable est cloisonnée par la clé kernel/OS/user/PID/TID.
- **Drapeaux de fin de ligne** : `\#NON-VAR`/`\#NO-VAR` (pas de substitution), `\#NO-FN`/`\#NON-FN`, `\#PAUSE`, `\#SAMEID`.
- **Conditions** : `IF/ "a" op "b" then: [instruction]`, puis `else:` et `End/ if`. Les opérateurs observés sont `==`, `!=`, `>` et `<`. Les opérandes sont des chaînes. Les comparaisons `>` et `<` sont numériques ou textuelles selon le contenu (à vérifier, §9).
- **Labels** : `:NOM:`, sans limite de nombre quand l'optimisation du noyau est désactivée, ce qui est le cas par défaut (LANGAGE.md §6). `GOTO/ NOM` sert à faire des boucles, car le langage n'a **pas de while ni de for**.
- **Fonctions** :
  - déclaration : `Declare/ nom.pointé(args) : LEVEL(n)` ;
  - définition : `Function/ nom(args)` … `End/ function` ;
  - retour : `return/ valeur` ;
  - appel inline : `/F:nom(args)`, remplacé dans la ligne par la valeur de retour.
- **Calcul inline** : `/C(expr)`, avec `+ - * /` et des parenthèses. La partie de ligne qui suit le calcul est perdue (« pas possible de placer du texte APRES l'opération », `Services.bas:1302`). Ce comportement est à reproduire tel quel.
- **Blocs GUI** : `Window/ nom` … `End/ Window` (idem pour `Button/`, `TextBlock/`, `Picturebox/`, `TextBox/`, `ListBox/`, `CheckBox/`, `ProgressBar/`, `Explorer/`). Les propriétés s'écrivent `.prop = "valeur"` (alias FR/EN : `.TITRE`/`.TITLE`, `.TX`/`.SX`…). `Create/` crée l'objet, et `@#var Create/` capture le handle dans `var`. Un `IF/` peut apparaître **à l'intérieur** d'un bloc.
- **Événements** : `.event = "fichier.cpc=MouseClick,Click,KeyEnter"`. C'est une chaîne exécutée **plus tard** par le noyau GUI.
- **Exécution de fichier** : `EXE/ & chemin` (avec `&`, l'appelant reprend ensuite ; sans `&`, il s'arrête après l'appelé, voir LANGAGE.md §2).

Une particularité doit être conservée : la recherche de fonction utilise `Instr(nom_table, NOM)`, c'est-à-dire une correspondance de **sous-chaîne**. Un appel à `gui.msgbox.icon` peut donc tomber sur une autre entrée qui contient ce nom. Le mode `compat` reproduit ce comportement. Le mode `strict` exige une correspondance exacte et émet un avertissement.

---

## 4. Front-end : lexer, parser, sémantique

### 4.1 Table de commandes unique

**Réalisé en phase 1** : `src/compiler/commands.def`, 77 entrées (commandes et propriétés GUI) tirées de la table du noyau. L'ordre compte : la première entrée contenue dans le premier mot gagne. La recherche est donc une sous-chaîne, faite une seule fois à la compilation, et non un hachage. Principe initial :

```c
/*  id            FR              EN              forme            handler noyau        */
CMD(TXT,         "TXT/",         "TXT/",          F_REST,          SYS_TXT)
CMD(SET,         "FIX/",         "SET/",          F_ASSIGN,        0)          /* compilé en OP_SETVAR */
CMD(GOTO,        "ALLER/",       "GOTO/",         F_IDENT,         0)          /* compilé en OP_JMP    */
CMD(IF,          "SI/",          "IF/",           F_COND,          0)
CMD(WINDOW,      "FENETRE/",     "WINDOW/",       F_GUIBLOCK,      SYS_GUI_WINDOW)
CMD(SYS,         "SYS/",         "SYS/",          F_SUBOPTS,       SYS_SYS)
...
```

À partir de ce fichier, on génère :

- un **hachage parfait** (gperf ou équivalent maison) sur le mot en majuscules, pour une reconnaissance en O(1) ;
- les fonctions de parsing par forme ;
- la table `SYSCALL` partagée avec le noyau, dans `Include/CCPC.bi`, générée elle aussi.

La même méthode s'applique aux propriétés GUI (`.TITRE`/`.TITLE`…) et aux sous-options (`/SCREEN`, `/LANG`…).

### 4.2 Lexer

**Réalisé en phase 1** (`src/compiler/lex.c`) sans liste de tokens. Le langage est textuel : le lexer découpe les lignes, retire les drapeaux `\#…`, puis transforme chaque argument en **gabarit**, une suite de morceaux `LIT`, `VAR`, `CALC` et `CALL` qui gardent leur texte exact. Conception initiale :

Le lexer travaille ligne par ligne (le langage est orienté ligne). Il produit les tokens suivants :

- `CMD` : mot terminé par `/` ;
- `OPT` : `/MOT` ;
- `IDENT` ;
- `STRING` : `"…"` ;
- `INTERP` : un segment `%NOM%` ;
- `CALC` : `/C(` ;
- `FCALL` : `/F:` ;
- `PROP` : `.prop` ;
- `LABEL` : `:X:` ;
- `CAPTURE` : `@#var` ;
- `FLAG` : `\#NO-VAR`… ;
- `OPER` : `== != < > =` ;
- `THEN` : `then:` ;
- `ELSE` : `else:` ;
- `TEXT` : le reste brut.

Il conserve le **texte source exact** de chaque argument, car beaucoup de commandes (`TXT/`) reçoivent le reste de la ligne tel quel.

Le lexer détecte aussi les BOM UTF-8 et UTF-16 et émet l'avertissement `AVT_079`, comme le fait le code actuel.

### 4.3 AST et passe sémantique

**Réalisé en phase 1** (`src/compiler/parse.c`, nœuds dans `include/ccpc.h`). Les contrôles sont faits pendant l'analyse : blocs, labels, instructions sans effet sur la ligne d'un `IF/`, noms contenant `CPC.`, dernière ligne tronquée. L'internement des noms de variables est reporté à la génération du bytecode (phase 2). Deux drapeaux demandent une attention particulière à la VM :

- `HOIST` : un `/F:` de la ligne `IF/` s'exécute avant le test ;
- `GUARD` : une opérande contient une variable. Si sa valeur contient un guillemet, un opérateur entouré d'espaces ou `then:`, le `IF/` doit être réanalysé en texte.

Les nœuds de l'AST sont : `Stmt{Cmd, Set, If, Goto, Label, FuncDef, Return, GuiBlock, Prop, Create, Exe, Raw}`. Les expressions sont `Concat(parts[])`, `Str`, `Var(sym)`, `Calc(expr)` et `FCall(sym,args)`.

La passe sémantique fait les choses suivantes :

1. Elle collecte les labels et les `Function/` du fichier. Leurs références avant définition sont autorisées.
2. Elle **interne** tous les noms de variables (en majuscules) dans une table de symboles. La VM utilise ensuite des index de symboles et non des chaînes.
3. Elle classe chaque ligne comme **statique** ou **dynamique** (§5.3).
4. Elle vérifie l'appariement `IF/…End/ if`, `Function/…End/ function` et `Bloc/…End/ Bloc`, avec une erreur au numéro de ligne d'origine.

---

## 5. Bytecode et VM

**Réalisé en phase 2** (`src/vm/`, API dans `include/ccpvm.h`). Ce qui a été construit diffère de la conception initiale sur quatre points :

- **Deux moteurs.** `exact.c` est le portage ligne à ligne de l'interpréteur ; il sert de référence (`ccpc run --exact`) et de repli. `emit.c` et `vm.c` compilent et exécutent les lignes dont le découpage ne dépend pas des valeurs.
- **Traits des valeurs.** Une valeur connaît les caractères à risque qu'elle contient (`%`, `/C(`, `"`, `:`, opérateur…). Si une instruction reçoit une valeur dont un trait est interdit, toute la ligne repart dans le moteur exact. C'est ce qui permet de compiler `%var%` sans perdre la compatibilité. Le LRU de lignes `EVAL` n'a pas été utile.
- **Pile des `IF/` conservée.** Le code garde la pile d'états du noyau au lieu de blocs structurés. Un `GOTO/` qui sort d'un bloc, ou y entre, se comporte donc comme l'original, sans l'arrêt à la 65ᵉ case.
- **Variables purgées.** Les variables de niveau 1 et 2 sont effacées à la fin du fichier ou de la fonction, sauf si un bloc GUI ou un thread a utilisé leur clé. Le noyau les garde jusqu'à saturation des 1 024 cases. Les TID viennent d'un compteur, et non d'un tirage au hasard.

Le jeu d'instructions réel est la liste `CCPVM_OPS` de `src/vm/vm.h` ; `ccpc run --disasm fichier` l'affiche. Les commandes du noyau, les fonctions `CPC.*(…)` et les blocs GUI sont transmis à l'hôte, qui les simule en phase 2.

### 5.1 Modèle

- **VM à pile.** Les valeurs sont des chaînes (le langage est « tout chaîne »), avec un cache numérique paresseux.
- **Valeur `ccp_val`** :
  ```c
  typedef struct { ccp_str *s; double num; uint8_t flags; } ccp_val;  /* HAS_NUM, NUM_VALID */
  ```
- **Chaînes** : `ccp_str{refcnt, len, hash, char data[]}`. Elles sont immuables et à comptage de références. Le hachage est calculé une fois. Les chaînes littérales sont pré-allouées dans le pool de constantes du chunk.
- **Contexte par thread Cpcdos** : un contexte `ccp_ctx` par TID, avec sa pile, son `ip`, le chunk courant, la pile d'appels, la clé d'authentification et le niveau courant. La VM est réentrante et n'a aucun état global mutable.
- **Coopératif** : la VM rend la main au scheduler CPinti (`doevents`) tous les N opcodes et sur tout `SYSCALL` bloquant. C'est indispensable, car les boucles `GOTO/` des scripts GUI (TASKMGR, COPY_GUI) tournent en continu.

### 5.2 Jeu d'instructions (première version)

| Opcode | Effet |
|---|---|
| `PUSHK k` | Empile la constante `k`. |
| `GETVAR sym` / `SETVAR sym` | Lecture et écriture de variable avec résolution par niveau (§5.4). |
| `CONCAT n` | Concatène les `n` valeurs du sommet. C'est la forme compilée de `"…%A%…%B%…"`. |
| `ADD SUB MUL DIV NEG` | Opérations de `/C(...)`, avec un formatage identique à `STR()` de FreeBASIC (§9). Réservées au mode `strict` et aux cas prouvés identiques : sinon, `compat` passe par le portage exact de `CCP_Calcul` (LANGAGE.md §8). |
| `CMPEQ CMPNE CMPLT CMPGT` | Comparaisons de `IF/`, selon les règles de l'interpréteur. |
| `JMP off` / `JZ off` | Compilation de `GOTO/`, `IF/`, `else:` et `End/ if`. |
| `CALL fn, argc` / `RET` | Appels de fonctions CpcdosC+. La résolution est faite au chargement, sans relecture de fichier. |
| `SYSCALL id, argc` | Appelle le handler noyau d'une commande (`TXT/`, `SYS/`, `COPY/`…). |
| `GUI_BEGIN type` / `GUI_PROP p` / `GUI_CREATE [capture sym]` | Prévu, non retenu en phase 4 : les lignes graphiques passent par le noyau (§10.1). Blocs GUI : construction d'un enregistrement de propriétés, puis création. |
| `EVAL` | Repli dynamique : la ligne texte reconstituée au sommet est compilée et exécutée (§5.3). |
| `EXE` | `EXE/` d'un autre fichier : charge ou compile le chunk et l'appelle. |
| `LINE n` | Numéro de ligne source, pour les erreurs ou le debug. Retiré en `-O1`. |
| `YIELD` | Point de préemption coopérative, inséré sur les sauts arrière. |

L'encodage utilise des opcodes sur 1 octet et des opérandes en varint ou sur 16 bits, pour des chunks compacts adaptés à un 486.

### 5.3 Le point dur : la substitution textuelle `%var%`

Dans l'interpréteur, `%var%` est remplacé **avant** l'analyse de la ligne. En théorie, une variable peut donc contenir un nom de commande, un opérateur, voire une ligne entière. Pour rester compatible à 100 % sans perdre le gain de compilation, chaque ligne est classée selon la position de ses `%var%` :

- **Statique**, de loin le cas le plus fréquent dans `bin/` : les `%var%` n'apparaissent qu'en **position de valeur** (argument, opérande, propriété, chaîne). La ligne est compilée en `CONCAT`, puis en opcode spécialisé.
- **Dynamique** : un `%var%` apparaît en position de commande, d'option, d'opérateur ou de nom de label, ou la ligne contient `/F:` ou `/C(` dont le texte dépend d'une variable. La ligne est alors compilée en `CONCAT` du texte, suivi de `EVAL`.
- `EVAL` compile la ligne obtenue en mini-chunk et la **met en cache** par hachage du texte final, dans un LRU de 256 entrées. Les événements GUI (`.event = "…"`) et les lignes saisies en console passent par le même mécanisme.

Le compilateur publie la statistique « % de lignes statiques », qui sert d'indicateur d'efficacité. Une option `-Wdynamic` liste les lignes dynamiques pour aider à réécrire les scripts.

Les drapeaux de ligne sont traités au moment de la compilation :

- `\#NO-VAR` : les `%…%` restent littéraux ;
- `\#NO-FN` : `/F:` reste littéral ;
- `\#PAUSE` : `SYSCALL PAUSE` ;
- `\#SAMEID` : bit dans l'opcode `EXE`/`CALL`.

### 5.4 Variables

- Il y a une table de hachage par (clé d'authentification, niveau). La clé est la paire d'entiers (`id`, `sym`) et non plus une chaîne `Bin()`.
- L'ordre de résolution de `GETVAR` est celui de `Gest_variables_Verif` (niveau 1, puis 2, …, puis 5). Il faut le reproduire exactement, avec des tests (§8).
- **Pont avec le noyau** : le code FreeBASIC lit et écrit des variables (`CPC.REP.KRNL`, `CPC_SYS.*`…) par `Gest_variables_LIRE/ENREG`. Pendant la migration, ces fonctions deviennent de **minces wrappers** au-dessus de la table de la VM (`ccpvm_var_get/set`, exportées en cdecl). Il n'existe ainsi qu'une seule source de vérité.
- Les variables système à valeur calculée (date, version…), dans `Recherche_Fonction_Var`, sont exposées comme des « symboles virtuels » qui appellent un callback noyau.

### 5.5 Fonctions

- Les `Declare/` et `Function/` alimentent une table globale (`nom → chunk, offset, argc, niveau`) **au chargement** du fichier, et non à chaque appel.
- Un appel `/F:nom(a,b)` dans une ligne statique devient `CALL`. Les arguments sont liés aux paramètres comme variables de niveau 1 dans une nouvelle frame, et le résultat (`return/`) remplace l'expression.
- La correspondance par sous-chaîne (§3) est résolue au chargement en mode `compat`. Si elle est ambiguë, la première entrée est choisie, comme le fait `For Boucle_Cherche = 1 to …`.

---

## 6. Format `.CPB` et cache

```
"CPB1" | u16 version_vm | u32 crc32_source | u32 taille_source | u32 mtime_source
       | u16 nb_const | constantes… | u16 nb_sym | noms… | u16 nb_fn | fonctions…
       | u16 nb_lignes_dbg | table ip→ligne | code…
```

Si la version de la VM, la taille, la date ou le CRC du `.CPC` ne correspondent plus, le fichier est recompilé silencieusement. Le `.CPB` est placé à côté du `.CPC` (noms 8.3 sous FreeDOS : `KRNL.CPB`).

Les `.CPB` sont toujours optionnels : le `.CPC` reste la source de vérité.

---

## 7. Où mettre de l'assembleur, et où ne pas en mettre

**Bilan de la phase 5 : aucun module assembleur n'est retenu.** Les modules prévus au départ ont été écrits ou simulés, puis mesurés avec la règle ci-dessous. Une fois les mauvais détours supprimés en C, il ne reste plus de point assez chaud pour eux.

| Module | Essai | Gain sur les bancs | Décision |
|---|---|---|---|
| Lecture d'un entier (`prim_int`) | GAS i386, 2 millions de tirages identiques au C | 1,7 × sur la fonction seule ; 8 % d'instructions et 10 à 14 % de temps sur `BOUCLE` | en C, `static inline` : même temps que l'assembleur |
| Recherche sans casse (`prim_index`) | GAS i386, mêmes tirages | 2 × sur la fonction seule ; rien sur les bancs | en C |
| `vm_dispatch.S` | aiguillage par sauts directs, en C (`goto *`) | 0 % d'instructions ; 0 à 7 % de temps sur `BOUCLE` | non écrit |
| `str_upper_hash.S`, `str_concat.S` | profil : moins de 5 % du temps | — | non écrits |

Si un module devait revenir, il serait écrit pour i386 en GAS, assemblé par l'`as` de DJGPP, toujours avec une implémentation de référence en C.

Le lexer, le parser et l'émetteur restent **en C**. Ils ne tournent qu'une fois par fichier, et l'assembleur n'y apporterait rien d'autre que de la dette.

Règle : on n'ajoute aucun module ASM sans mesure préalable (§8.3) montrant au moins 15 % de gain sur un banc de test.

---

## 8. Stratégie de compatibilité et de tests

### 8.1 Corpus

Le corpus est constitué de tous les `.CPC` de `bin/` (KRNL, CONFIG/ENV_*, OS/MyOS, environ 5 600 lignes). Ce sont les tests d'acceptation :

1. **Compilation** : tous les fichiers compilent sans erreur. Le taux de lignes statiques est publié.
2. **Golden tests du parser** : `ccpc --dump-ast` et `--dump-bc` sont comparés à des fichiers de référence versionnés.

### 8.2 Tests différentiels (le cœur de la garantie de compatibilité)

On ajoute à l'interpréteur FreeBASIC actuel un mode **trace**, `CCP/ /TRACE = 1`. Il journalise chaque commande effectivement exécutée **après substitution**, avec ses arguments finaux, ainsi que chaque écriture de variable.

La VM produit la même trace au niveau `SYSCALL` et `SETVAR`. Un script compare les deux traces pour chaque script du corpus, dans QEMU (`make vm-trace`). Toute divergence est un bug, sauf si elle est documentée comme un comportement `strict`.

### 8.3 Performances

Un banc de test `bench/*.CPC` couvre :

- une boucle `GOTO/` de 100 000 itérations avec `SET/` et `IF/` ;
- 10 000 appels `/F:` ;
- des chaînes `/C()` ;
- la création de 200 objets GUI.

On mesure la durée de l'ancien interpréteur et de la VM, sur VM 486 et sur VM Pentium.

**Mesures de phase 2** (2026-12-22). Tout tourne dans la même machine QEMU (WHPX). Le noyau exécute `tests/phase2/W3.CPC`, trace coupée ; la VM est `CCPC.EXE` (DJGPP, `make ccpc-dos`) lancé sous FreeDOS, avec les scripts de `bench/`. L'horloge DOS avance par pas de 55 ms, d'où les fourchettes.

| Par tour de boucle | Noyau actuel | VM |
|---|---|---|
| `SET/ I++` puis `IF/ … then: GOTO/` | 4,4 ms | 0,3 à 0,6 µs |
| même boucle avec un appel `/F:` | 61 ms | 1,1 µs |
| même boucle avec `/C()` | 6,8 ms (un calcul) | 3,3 à 3,9 µs (deux calculs) |

Ces chiffres ne sont pas un gain global : le noyau rend aussi la main au système pendant ses boucles, ce que la VM ne fait pas encore, et les commandes (`TXT/`, GUI, fichiers) garderont leur coût. Le gain réel est mesuré ci-dessous.

**Mesures de phase 3** (2026-12-22), dans le noyau, même machine QEMU, trace coupée. L'horloge avance par pas de 55 ms : « < » indique une durée trop courte pour elle.

| Par tour de boucle | `ENGINE = LEGACY` | `ENGINE = VM` |
|---|---|---|
| `SET/ I++` puis `IF/ … then: GOTO/` | 2,9 ms | 1,1 µs |
| même boucle avec un appel `/F:` | 31 ms | < 3 µs |
| même boucle avec `/C()` | 3,6 ms | 6 µs |
| même boucle avec `EXE/` d'un fichier d'une ligne | 31,5 ms | < 28 µs |
| même boucle avec `TXT/` | 4,0 ms | 0,06 ms |

**Mesures de phase 4** (2026-12-22), mêmes conditions. Ici le temps restant de la VM est celui du noyau : analyse des propriétés, messages à l'écran, dessin.

| Par tour de boucle | `ENGINE = LEGACY` | `ENGINE = VM` |
|---|---|---|
| bloc `window/` de 10 propriétés, sans `create/` | 16,5 ms | 1,6 ms |
| `textblock/ /modif:` avec `.text` et `create/` | 6,8 ms | 1,6 ms |
| `textblock/ /modif:` avec lecture de `.px` et `.py` | 7,0 ms | 2,4 ms |

**Mesures de phase 5** (2026-12-22). D'abord la VM seule, `CCPC.EXE` sous FreeDOS, les deux versions en alternance dans la même machine QEMU (WHPX), meilleur temps de deux passes, sur des versions longues de `bench/` :

| Banc | Phase 4 | Phase 5 | Gain |
|---|---|---|---|
| `BOUCLE` (24 millions de tours) | 6,65 s | 1,32 s | 5,0 × |
| `CALCUL` (1 million de tours, trois opérations) | 2,75 s | 0,44 s | 6,3 × |
| `BLOCS` (3,6 millions de tours) | 4,07 s | 2,47 s | 1,6 × |
| `APPEL` (4 millions d'appels) | 2,97 s | 1,81 s | 1,6 × |

Puis dans le noyau, trace coupée, écran de démarrage affiché. Les deux noyaux tournent en même temps, chacun dans sa machine.

| Par tour de boucle | `LEGACY` | VM, phase 4 | VM, phase 5 |
|---|---|---|---|
| `SET/ I++` puis `IF/ … then: GOTO/` | 2,9 ms | 0,74 µs | 0,55 µs |
| même boucle avec un appel `/F:` | 30 à 60 ms | 1,5 µs | 1,1 µs |
| même boucle avec `/C()` | 3 à 7 ms | 4,0 µs | 1,0 µs |
| même boucle avec `TXT/` | 2,8 à 4,0 ms | 0,088 ms | 0,008 ms |
| même boucle avec `EXE/ &` d'un fichier d'une ligne | 11 à 14 ms | ≈ 0,02 ms | ≈ 0,03 ms (un battement d'horloge d'écart) |
| bloc `window/` de 7 propriétés, sans `create/` | — | 0,99 ms | 0,17 ms |

L'objectif de 10 × sur les boucles `GOTO/` est donc largement dépassé (environ 5 000 ×). Dans le noyau, une boucle vide passe surtout son temps à rendre la main aux autres threads. Les gains viennent de :

- **Noyau** : `DEBUG()`, appelé à chaque commande, mettait en forme la date et relisait l'horloge RTC (ports lents) même pour un message jamais affiché. La date n'est plus formée que si le message sort quelque part, et la RTC est lue une fois par battement d'horloge. La recherche de commande garde 64 mots en mémoire au lieu d'un, et les 69 sections de `CpcdosCP_SHELL` sautent leur préambule si la commande n'est pas la leur. `LEGACY` en profite aussi, mais l'attente de l'horloge domine son temps.
- **VM** : entiers lus, comparés et incrémentés sans passer par `strtod` ni `printf` ; valeurs courtes prises dans une réserve au lieu de `malloc` ; `/C(a op b op c…)` calculé directement, avec les mêmes priorités inhabituelles que l'original.

Pour comparer deux versions de la VM, mettre les exécutables dans la **même** machine et alterner : d'une machine à l'autre, l'écart entre cœurs du PC dépasse les gains cherchés. Pour un compte exact, `-accel tcg -icount shift=4,sleep=off` chronomètre en nombre d'instructions.

Une grande part du temps de `LEGACY` vient de l'attente de l'horloge (§10.1). Un script qui passe son temps dans les fichiers ou l'interface graphique gagnera beaucoup moins.

### 8.4 Tests unitaires hôtes

`make ccpc-test` lance `tests/run.py` (analyse) puis `tests/vmtest.py` (VM) : traces du noyau, comparaison des deux moteurs sur tous les scripts de test, puis sur 800 programmes aléatoires (`SEED=n` pour en changer). `tests/fuzz.c` compare les raccourcis de `/C()` à l'algorithme complet, puis soumet l'analyse et la VM à des entrées aléatoires sous ASan et UBSan. `make ccpc-bench` lance les bancs de test.


Le compilateur et la VM sont du C99 portable, sans dépendance au noyau. Les syscalls sont remplacés par des stubs. Ils compilent donc sous Windows et Linux (mingw/w64devkit, gcc, clang) pour une CI rapide. Un job s'ajoute à AppVeyor.

---

## 9. Pièges de compatibilité identifiés

- **Nombres** : `/C()` et les comparaisons passent par des `double` FreeBASIC. Le format de sortie de `STR()` (pas de zéros superflus, notation scientifique au-delà de 1e16…) doit être reproduit exactement. Le bug connu de la soustraction d'un négatif doit l'être aussi en mode `compat`.
- **Chaînes FreeBASIC** : indices commençant à 1, `Instr`, `Mid` et `Ucase` sur des octets (CP437 ou CP850), sans gestion de l'UTF-8.
- **`IF/`** : à documenter en lisant `CpcdosCP.bas` :
  - les règles de comparaison numérique ou textuelle pour `<` et `>` ;
  - le comportement de `then: instruction` sur une ligne ;
  - le comportement de `else:` seul ;
  - les imbrications (jusqu'à 64 niveaux, `PILE_SI(0 to 64)`).
- **`/C(...)`** : le texte qui suit l'expression est tronqué.
- **Limites actuelles** : 31 labels par fichier avec l'optimisation du noyau seulement, 256 fonctions publiques. La VM les lève en mode `strict` et les garde comme avertissements en mode `compat`.
- **Langue** : les messages d'erreur FR/EN passent par `ERRAVT()`. Les codes (`ERR_050`, `AVT_079`…) restent identiques.

---

## 10. Intégration dans OS2.1

```
CCPC/
  ARCHITECTURE.md        ce document
  src/compiler/          commands.def table.c lex.c parse.c dump.c
  src/vm/                exact.c emit.c vm.c vars.c calc.c str.c
  src/kernel/glue.c      pont avec le noyau FreeBASIC (`ccpc_k_*`, `ccpc_h_*`)
  src/tools/             CLI : ccpc [--dump-ast] [-Wdynamic] fichier.CPC, ccpc run (exécution)
  include/ccpc.h         API publique (cdecl)
  tests/  bench/
  (règles dans le Makefile racine) → out/lib/libccpc.a (DJGPP), plus une cible hôte
```

1. Le `Makefile` racine (GNU Make, qui remplace CWC) reçoit une étape `ccpc` → `out/lib/libccpc.a`. L'édition de liens de `CPCLDR.EXE` ajoute `-l ccpc`, et `make ccpc` construit le compilateur pour le PC, et `make ccpc-test` lance `tests/run.py`.
2. `OS2.1/Cpcdos/Include/CCPC.bi` déclare les fonctions `ccpc_k_*` que le noyau appelle. `CpcdosCP/CCPC.bas` contient les fonctions `ccpc_h_*` que la VM appelle (commandes, `CPC.*`, chemins, threads, messages, trace).
3. **Interrupteur** : la VM est le moteur par défaut depuis la phase 6, y compris pour `KRNL.CPC`. `CCP/ /ENGINE = LEGACY` revient à l'ancien interpréteur pour les fichiers lancés **ensuite** ; un fichier en cours finit avec son moteur. Sans valeur, la commande affiche le moteur actif. `make LEGACY=0` construit un noyau sans l'ancien interpréteur : la valeur `LEGACY` y est refusée.
4. **Syscalls** : chaque `SYSCALL` dont le handler n'est pas encore porté appelle `CpcdosCP_SHELL()` avec la ligne **déjà substituée et pré-découpée**. La VM supprime ainsi le coût du parsing, des variables et du contrôle de flux, tout en réutilisant l'implémentation existante des commandes. Les commandes sont des méthodes FreeBASIC séparées (§10.2).

### 10.1 Ce qui est en place (phases 3 et 4)

- **Point d'entrée** : `Cmd_Exe()` donne ses paramètres à `ccpc_k_exe`. `NULL` en retour signifie que le noyau doit faire le travail : programme PE ou LLVM, nouveau thread, fonction `CPC.*`.
- **Ligne prête** : la VM rappelle `CpcdosCP_SHELL` avec `Param_1 = _CCPC_LIGNE_PRETE - Param_1`. Le noyau saute alors les commentaires, les options `\#…`, `/F:`, la substitution, `/C()` et la trace `C`, déjà faits.
- **Objets graphiques** (phase 4) : la VM exécute aussi les fichiers qui en contiennent. L'état d'un objet en cours de description et le traitement des retours `IUG:…` sont sortis de `CpcdosCP_SHELL` vers `CpcdosCP/CCP_IUG.bas` (type `_CCP_IUG__`), utilisé par les deux moteurs. La VM y accède par trois rappels, `gui_open`, `gui` et `gui_close`.
- **Thème graphique** : ses quelque 60 variables ne sont lues que si le fichier ou la fonction contient un bloc graphique, et non plus à chaque `EXE/`.
- **Événements** : le noyau les lance par `EXE/ fichier /FN:objet.Evenement()`. Ils profitent donc du cache de fichiers compilés, sans mécanisme de plus.
- **Variables** : une seule table, dans la VM, pour les deux moteurs. `Gest_variables_*` n'est plus qu'une façade. Les limites de 1 024 variables par niveau disparaissent.
- **Fonctions** : la table du noyau reste la référence ; `DECLARE/` en envoie une copie à la VM.
- **TID** : avec le moteur VM, chaque fichier reçoit un TID unique, au lieu d'un nombre au hasard qui pouvait être celui d'un autre fichier en cours.
- **Main rendue aux autres threads** : l'ancien moteur le fait toutes les 25 lignes, et chaque passage peut attendre l'horloge de la machine. La VM le fait une fois par battement d'horloge (55 ms).
- **Fichiers en cache** : date et taille sont relues après chaque retour au noyau, seul moment où un fichier peut changer. Un fichier de moins de 4 s est toujours relu.
- **Handles d'objets** : le noyau les tirait au hasard entre 100 et 999, sans contrôle ; deux objets pouvaient avoir le même. `Generer_Handle()` ne redonne plus un numéro déjà attribué. Cela vaut pour les deux moteurs.

### 10.2 Découpage des commandes (phase 6)

`CpcdosCP_SHELL` était une seule fonction de 19 450 lignes, qui comparait la commande à 69 sections l'une après l'autre. Elle ne fait plus que remplir un contexte, le type `_CCP_CMD__` (`Include/CCP_CMD.bi`), et le lancer.

| Fichier de `CpcdosCP/` | Contenu |
|---|---|
| `CCP_CMD.bas` | Préparation de la ligne, recherche de la commande, appel direct par numéro, aide, erreurs |
| `CMD_CONS.bas` | `HELP/` `REM/` `CLS/` `TXT/` `LOC/` `STOPK/` `COLORF/` `COLORB/` `MSGBOX/` |
| `CMD_FICH.bas` | `DELETE/` `COPY/` `RENAME/` `FOLDER/` `DIR/` `DECOMPRESS/` `OPEN/` `WRITE/` |
| `CMD_FLUX.bas` | `SET/` `DECLARE/` `FUNCTION/` `RETURN/` `IF/` `END/` `STOP/` `GOTO/` |
| `CMD_OBJ.bas` | `GUI/` `CREATE/` `REFRESH/` `CLOSE/` et les neuf types d'objets |
| `CMD_PROP.bas` | Les vingt propriétés (`.title`, `.px`…) |
| `CMD_RES.bas` | `PING/` `DOWNLOAD/` `SERVER/` `CLIENT/` |
| `CMD_SYS.bas` | `CCP/` `SYS/` `START/` `LOGIN/` `CMD/` `DOS/` |
| `CMD_EXE.bas` | `EXE/` : VM, programmes PE et LLVM, threads, fonctions `CPC.*` appelées hors d'un fichier |
| `LEGACY.bas` | L'ancien interpréteur de fichiers, absent avec `LEGACY=0` |

- **Une commande = une méthode**, `Cmd_Txt()` par exemple. Ses variables communes sont les champs du contexte, avec les noms d'origine : le corps des commandes n'a pas changé. `Lire_Param()` remplace l'en-tête qui était recopié dans chaque section.
- **Ajouter une commande** : l'ajouter à `CCP_Noms` et à `Appeler()` dans `CCP_CMD.bas`, déclarer sa méthode dans `CCP_CMD.bi`, son mot dans `_INIT_CpcdosCP_CMD()` et dans `CCPC/src/compiler/commands.def`.
- **Moteur changé en cours de route** : `ccpc_k_engine()` prévient la VM, qui rend alors au noyau les `EXE/` des fichiers qu'elle exécute.
- **`LOGIN/`** ne répond pas, comme avant : son nom est comparé en majuscules à un mot mis en minuscules.

Différence visible : avec `DEBUG` actif, les messages « `[SHELL CC+] > …` » n'apparaissent pas pour les lignes exécutées dans la VM.

---

## 11. Feuille de route

| Phase | Contenu | Critère de sortie |
|---|---|---|
| **0. Spécification** | Ce document. Lecture ciblée de `CpcdosCP.bas` pour `IF/`, `SET/`, `/C`, la résolution des variables et `EXE/`. Ajout du mode trace dans l'interpréteur actuel. | Spécification du langage `CCPC/LANGAGE.md` validée. Traces de référence du corpus enregistrées. |
| **1. Front-end** ✅ | `commands.def`, lexer, parser, sémantique, `ccpc --dump-ast` (hôte). | Atteint : 83 scripts, 2 951 instructions, aucune dynamique. 764 lignes comparées au vrai noyau sans écart. |
| **2. VM cœur (C)** ✅ | Valeurs, chaînes, variables, `SET/`, `IF/`, `GOTO/`, `/C`, fonctions, `EVAL`, avec syscalls en stubs (hôte). | Atteint : 9 traces du noyau (4 427 événements) identiques, avec et sans bytecode ; bancs de test au §8.3. |
| **3. Intégration OS2.1** ✅ | `LIBccpc.a` DJGPP, `CCPC.bi`, pont des variables, syscalls via `CpcdosCP_SHELL` substitué, `CCP/ /ENGINE`. | Atteint : `KRNL.CPC` et le bureau MyOS démarrent avec `ENGINE = VM` ; traces identiques à `LEGACY` (`make vm-compare`). |
| **4. Blocs GUI et événements** ✅ | Traitement des objets partagé (`CCP_IUG.bas`), rappels `gui_*` de la VM. Pas d'opcodes `GUI_*` : les lignes passent par le noyau. | Atteint : traces identiques sur les neuf types d'objets, la copie, les boîtes, `TASKMGR.CPC` et ses événements, la console, l'explorateur, le menu contextuel (`tests/phase4`) ; même affichage du bureau. Reste non automatisé : la souris sur les boutons du gestionnaire. |
| **5. ASM et performances** ✅ | Profilage du noyau et de la VM, chemins courts en C, essais d'assembleur (§7). | Atteint : gains publiés au §8.3 (boucle `GOTO/` environ 5 000 × plus rapide que `LEGACY`). Aucun module assembleur retenu : gain mesuré sous les 15 % exigés. |
| **6. Extraction des handlers** ✅ | Les 69 commandes sorties du monolithe dans `CMD_*.bas` (§10.2), VM par défaut, `make LEGACY=0`. | Atteint : le noyau sans `LEGACY` démarre jusqu'au bureau avec la même trace que celui de la phase 5 (3 413 événements comparés). `tests/phase6` appelle l'aide de toutes les commandes. Vitesse inchangée. |
