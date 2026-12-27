# Spécification du langage CpcdosC+ (tel qu'implémenté dans OS2.1)

> Phase 0 de [ARCHITECTURE.md](ARCHITECTURE.md).
>
> Ce document décrit le **comportement réel** de l'interpréteur FreeBASIC (`OS2.1/Cpcdos/CpcdosCP/`). Il ne décrit pas le comportement souhaitable : c'est le contrat que CCPC doit respecter en mode `compat`.
>
> **Légende**
> - ✅ : lu et vérifié dans le code (la référence est donnée).
> - 🔍 : déduit du code mais à confirmer par la trace (§12).
> - ⚠️ : bizarrerie à reproduire en `compat`, à signaler ou à interdire en `strict`.
>
> Fichiers de référence :
> - `CpcdosCP.bas` : `CpcdosCP_SHELL`, environ 23 500 lignes. Les numéros de ligne sont ceux d'avant le découpage de la phase 6 (révision `0fc65401`). Ce code est maintenant dans `CCP_CMD.bas`, `CMD_*.bas` et `LEGACY.bas` (ARCHITECTURE.md §10.2) ;
> - `Services.bas` : variables, fonctions, `/C` ;
> - `Include/CpcdosCP.bi`.

---

## 1. Modèle d'exécution

✅ Tout passe par `CpcdosCP_SHELL(commande, clé, niveau, p1, p2) → String`. La valeur de retour est une chaîne qui sert aussi de **canal de contrôle** vers l'exécuteur de fichier (`EXE/`). Valeurs observées :

| Retour | Sens | Émis par |
|---|---|---|
| `"SI:ALORS"` | Bloc `IF/` multiligne, condition vraie | `IF/` (`CpcdosCP.bas:9381`) |
| `"SI:SINON"` | Bloc `IF/` multiligne, condition fausse | `IF/` (`:9402`) |
| `"SI:FAUX"` | `IF/` mono-ligne faux, sans `else:` : rien à faire | `IF/` (`:9400`) |
| `"SI:FIN"` | Fin d'un bloc `IF/` (`End/ if`) | `END/` |
| `"ALLER/ <label>"` | Saut | `GOTO/` (`:10113`), propagé par `IF/ … then: goto/` |
| `"FONCTION-RETOUR:<val>"` | Retour de fonction | `RETURN/` (`:10228`) |
| `"FONCTION:…"` | Début de `Function/` : le corps est sauté en exécution normale | `FUNCTION/` |
| `"FONCTION:FIN"` | Fin de fonction | `END/ function` |
| `"FIX_NIVEAU1"`…`"FIX_NIVEAU5"` | Changement du niveau courant | `CCP/ /SET.LEVEL = n` (`:12270`) |
| `"STOP:FIN"`, `"&NONRETOUR"` | Arrêt de l'exécution du fichier | `STOP/`… |
| `"ERR_009"` | Label introuvable | |
| `"ERR_010"` | Erreur de syntaxe | |
| `"ERR_050"` | Erreur de fonction | |
| `"#STOP_ERREUR#"` | Erreur | |
| `"#DISCRETION:0/1"` | Mode discret | |
| `"SWITCH:OS_ID=<nom>"` | Changement d'OS | |
| `"IUG:…~MODIF#…"` | Modification d'un objet GUI | |

CCPC remplace ce canal par de vrais opcodes de contrôle (`JMP`, `RET`…). La VM doit cependant **comprendre** ces retours quand un `SYSCALL` est délégué à `CpcdosCP_SHELL` (phase 3).

---

## 2. Lecture d'un fichier (`EXE/`)

✅ `CpcdosCP.bas:13040-14340`.

1. Le fichier entier est lu (`Lire_fichier_complet`) **à chaque `EXE/` et à chaque appel de fonction**.
2. **Découpage des lignes** : on cherche `CRLF`, sinon `CR`, sinon `LF`, à partir de la position courante. La ligne est `LTRIM`ée (espaces puis tabulations).
   - ⚠️ Tant qu'il reste un `CRLF` plus loin, un `LF` isolé **reste dans la ligne** (✅ trace `lignes_1`).
   - ⚠️ Une dernière ligne sans `CRLF` final **perd ses 2 derniers caractères** : `ABCDEF` devient `ABCD` (✅ trace `lignes_1`). Dans `bin/`, `Tests/test2.cpc` et `KRNL/INIT/TELNET.CPC` sont concernés.
3. **Pré-passe des labels**, uniquement si `Cpcdos_Optimisation > 0` (§6).
4. **Variables implicites** de niveau 2 posées au début, avant toute ligne :
   - `_EXE_PATH_` : chemin du fichier ;
   - `_EXE_PATH_DIR_` : dossier, coupé au dernier `/` ou `\` ;
   - `_EXE_PID_` ;
   - `_EXE_TID_` ;
   - `_EXE_DATE_` : `AAAA-MM-JJ HH:MM:SS`, sans zéro devant les nombres (`2026-1-5 9:4:0`).
5. ⚠️ **Environ 60 variables du thème GUI** (`CPC_GUI.WINDOW.*`, niveau 3) sont lues au début de **chaque** `EXE/` (`:13250-13400`). Ce coût est fixe pour chaque appel de fonction. CCPC doit les lire **paresseusement**, au premier bloc GUI.
6. **Nouvelle clé** : chaque `EXE/` reçoit `TID' = TID + RND(50..99)`, sauf `\#SAMEID` ou appel de fonction (`:13160`). Les variables de niveau 1 et 2 sont donc **locales à l'exécution du fichier** (§4.3).
7. ⚠️ **`EXE/` avec ou sans `&`** (✅ trace `sondes_1`, `:12803-12817` et `:14314`) :
   - `EXE/ & fichier` renvoie `&RETOUR` : l'appelant **reprend** à la ligne suivante quand l'appelé est terminé ;
   - `EXE/ fichier` renvoie `&NONRETOUR` : l'appelé s'exécute, puis l'appelant **s'arrête** (`EXIT while`). Les lignes suivantes ne sont jamais lues ;
   - `EXE/ &+ fichier` lance l'appelé dans un autre thread ;
   - `EXE/ fichier /FN:nom()` sans `&` arrête aussi l'appelant (✅ trace `sondes_3`). ⚠️ `TASKMGR.CPC` (lignes 157 et 168) sort donc de sa boucle après le premier rafraîchissement.
8. **Coopératif** : `doevents(0)` toutes les 24 lignes non vides (42 si `Cpcdos_Optimisation = 2`), sauf en section critique.

### 2.1 Lignes ignorées

✅ Les lignes suivantes sont ignorées (`:13700`, `CpcdosCP.bas:268-283`) :

- ligne vide après `LTRIM`, ou ligne de moins de 3 caractères ;
- ligne commençant par `// `, `//<TAB>`, `///`, `' ` ou `''` ;
- ligne commençant par `REM/` (insensible à la casse) après `LTRIM`. Ailleurs dans le premier mot, c'est la commande n° 1, qui ne fait rien : le résultat est le même. `txt/ rem/` n'est pas un commentaire.

---

## 3. Traitement d'une ligne (`CpcdosCP_SHELL`)

L'ordre exact est **significatif** (✅ `CpcdosCP.bas:236-830`) :

1. `LTRIM` des espaces et tabulations. Une ligne de moins de 3 caractères est abandonnée.
2. Si la ligne contient un BOM UTF-8 ou UTF-16, l'avertissement `AVT_079` est émis et la ligne est abandonnée.
3. **Drapeaux de fin de ligne** (insensibles à la casse). Le texte est **coupé à partir du drapeau** :
   - `\#NON-VAR` ou `\#NO-VAR` : pas de substitution `%…%` ;
   - `\#NO-FN` ou `\#NON-FN` : pas d'appel `/F:`. ⚠️ Ces 4 drapeaux sont exclusifs : seul le premier testé est pris en compte (`elseif`).
   - `\#PAUSE` ;
   - `\#SAMEID` : garde la clé (TID) courante.
4. `#CTX_TEXTBOX_{COPY,CUT,PAST,DEL} <nom>` : actions internes du menu contextuel. Ce cas n'est pas à compiler et reste un `SYSCALL` interne.
5. `##FONCTION=:<fichier>:=##<reste>` : préfixe interne ajouté par `EXE/` quand la ligne contient `/F:` (§7.2).
6. **Appel inline `/F:nom(args)`**, si `\#NO-FN` est absent et que la ligne n'est pas `CMD/ … /CMD|/THREAD`. ⚠️ Cet appel a lieu **AVANT** la substitution `%var%` de la ligne. Les arguments sont transmis bruts et substitués dans la fonction appelée (🔍).
7. Si `/FN:` est présent, la ligne n'est pas substituée (appel interne).
8. **Substitution `%var%`** (§4.2), seulement s'il y a au moins deux `%`. Si une variable est introuvable, **la ligne entière n'est pas exécutée** (`AVT_008`), sauf exception `IF/` (§4.2).
9. **Calcul `/C(…)`** (§8).
10. **Reconnaissance de la commande** (§3.1).
11. **Préfixe `@`** (§3.2), puis exécution du handler.

### 3.1 Reconnaissance de la commande ⚠️⚠️

✅ `CpcdosCP.bas:735-850`, confirmé par la trace S8.

- La ligne est mise en majuscules (`CMD_tst`), puis on en extrait **le premier mot** (`tst_Cap`) : tout ce qui précède le premier **espace** (une tabulation ne coupe pas). Si ce mot commence par `@`, `tst_Cap` va du début de la ligne au **deuxième** espace : `@#VAR CMD/`.
- On parcourt la table `1.._MAX_CMD_CCP` (150). Les entrées vides avant 128 sont sautées jusqu'à 128 (propriétés GUI). Pour chaque index, on teste d'abord l'anglais puis le français avec `Instr(tst_Cap, mot) > 0`, **n'importe où dans ce premier mot**.
- La **première entrée de la table** trouvée gagne, et non celle qui commence le mot.
- Les arguments sont ensuite extraits **comme si la commande était en tête** : `Param = MID(ligne, CommPosition + Len(cmd) + 2)`, où `CommPosition` vaut 0 sans `@`.

**Exemples :**

| Ligne | Commande exécutée | Pourquoi |
|---|---|---|
| `TXT/ texte contenant CLS/ au milieu` | `TXT/` (✅ trace S8) | `CLS/` n'est pas dans le premier mot. |
| `SET/ X = C:\TXT/a` | `SET/` | Idem. |
| `TXT/CLS/ x` | ⚠️ `CLS/` (index 3 < 4) | Les deux mots-clés sont dans le premier mot, et l'index le plus bas gagne. |

- Propriétés GUI (index ≥ 128, `.TITLE`, `.PX`…) : règle d'exclusion spéciale quand le mot commence par `.`. Elle protège les chemins `./`, `.\`, `/.`, `\.` et les `x = a.b` dont le point suit le `=`.
- Il y a un cache d'une entrée (variables `Static`) : si le premier mot est identique au précédent, le résultat est réutilisé.
- L'utilisation d'un mot-clé français émet une fois l'avertissement « French syntax is deprecated ».

**Table (index : FR | EN)**, extraite de `_INIT_CpcdosCP_CMD` (`CpcdosCP.bas:96-232`) :

```
 1 REM/|REM/            2 AIDE/|HELP/          3 CLS/|CLS/          4 TXT/|TXT/
 5 FIX/|SET/            6 ALLER/|GOTO/         7 CCP/|CCP/          8 EXE/|EXE/
 9 SYS/|SYS/           10 FERMER/|CLOSE/      11 COULEURC/|COLORF/ 12 STOPK/|STOPK/
13 SERVEUR/|SERVER/    14 PING/|PING/         15 TELECHARGER/|DOWNLOAD/
16 DOS/|DOS/           17 CMD/|CMD/           18 LOGIN/|LOGIN/     19 OUVRIR/|OPEN/
20 TEXTEBLOC/|TEXTBLOCK/                      21 SI/|IF/           22 FIN/|END/
23 FONCTION/|FUNCTION/ 24 ECRIRE/|WRITE/      25 DECLARER/|DECLARE/
26 IUG/|GUI/           27 STOP/|STOP/         28 RETOUR/|RETURN/   29 FENETRE/|WINDOW/
30 CREER/|CREATE/      31 IMAGEBOX/|PICTUREBOX/                    32 CLIENT/|CLIENT/
33 COULEURF/|COLORB/   34 BOUTON/|BUTTON/     35 POS/|LOC/         36 DEMARRER/|START/
37 SUPPRIMER/|DELETE/  38 COPIER/|COPY/       39 DEPLACER/|MOVE/   40 RENOMMER/|RENAME/
41 TEXTEBOX/|TEXTBOX/  42 DOSSIER/|FOLDER/    43 REP/|DIR/         44 BARREPROGRESSION/|PROGRESSBAR/
45 MESSAGE/|MSGBOX/    46 CHECKBOX/|CHECKBOX/ 47 ACTUALISER/|REFRESH/
48 DECOMPRESSER/|DECOMPRESS/                  49 COMPRESSER/|COMPRESS/
50 EXPLORER/|EXPLORER/ 51 LISTBOX/|LISTBOX/   52-54 fix/|set/ (doublons en minuscules)
128 .COULEURTITRE|.TITLECOLOR  129 .NOM|.NAME   130 .PID|.PID   131 .PARAMETRES|.PARAMETERS
132 .PX|.PX  133 .PY|.PY  134 .TX|.SX  135 .TY|.SY  136 .COULEURFENETRE|.WINDOWCOLOR
137 .TITRE|.TITLE  138 .COULEURFOND|.BACKCOLOR  139 .ICONE|.ICON  140 .IMGTITRE|.TITLEIMG
141 .IMAGE|.IMAGE  142 .OPACITE|.OPACITY  143 .COULEURTEXTE|.TEXTCOLOR  144 .EVENEMENT|.EVENT
145 .TEXTE|.TEXT  146 .HANDLE|.HANDLE  147 .VALEUR|.VALUE  148-150 .COULEURFOND|.BACKCOLOR
```

⚠️ Comme le test est `Instr`, l'ordre crée aussi des collisions **entre mots-clés** :

- `REP/` (43) est contenu dans `TELECHARGER/`, `DECOMPRESSER/` et `COMPRESSER/`. Ces mots sont à des index plus bas, donc ils l'emportent.
- `.PX` (132) est contenu dans `.PX…`, et `.TEXTE` (145) dans `.TEXTCOLOR`. Or `.COULEURTEXTE|.TEXTCOLOR` (143) passe avant `.TEXT` (145) : c'est cohérent.
- `.IMAGE` (141) est contenu dans `.TITLEIMG`/`.IMGTITRE` (140), qui passe avant : c'est correct.

CCPC doit reproduire **exactement** cet algorithme (premier index de table dont le mot-clé est sous-chaîne du premier mot en majuscules). Le résultat est **pré-calculé à la compilation**, sauf si le premier mot contient lui-même un `%var%` (§11).

### 3.2 Préfixe `@` (redirection de sortie)

✅ `CCP_Verifier_Syntaxe` (`Services.bas:44`) contrôle ce qui précède la commande.

| Préfixe | Code | Effet |
|---|---|---|
| (rien) | 0 | Affichage normal. |
| `@` | 1 | Exécution silencieuse (« fantôme »). |
| `@#var` | 3 | Le résultat est capturé dans `var`, qui est d'abord mis à `\#NULL`. Le nom ne doit contenir ni `:`, ni `/`, ni `\`. |
| `@$fichier` | 2 | Le résultat est redirigé dans un fichier. `/ : \ .` sont autorisés. |
| autre caractère | > 10 | Erreur de syntaxe : la commande est ignorée. |

En présence de `@`, `CommPosition` vaut la position du premier espace, et la commande est attendue juste après.

---

## 4. Variables

### 4.1 Affectation : `SET/` (`FIX/`)

✅ `CpcdosCP.bas:2686-3609`.

| Forme | Effet |
|---|---|
| `SET/ NOM = valeur` | `NOM` est tronqué (espaces et tabulations). La valeur est **tout ce qui suit le premier `=`**, moins **un seul** espace initial. ⚠️ Les guillemets éventuels sont **conservés** dans la valeur : `SET/ X = "abc"` stocke les 5 caractères `"abc"` (✅ trace S1). |
| `SET/ NOM++` / `SET/ NOM--` | Équivaut à `SET/ NOM = Val(NOM) ± 1`, avec le format `STR` de FreeBASIC. ⚠️ La lecture se fait toujours au niveau 2 : une variable de niveau 1 est vue comme absente, donc `++` y écrit 1 (✅ trace `vm_A1`, `W2.CPC`). |
| `SET/ NOM[i]` | Les tableaux sont des variables nommées `NOM[i]`. Un index non numérique est remplacé par la valeur de la variable (🔍, `Gest_variables_LIRE`). |
| `SET/ T[1 TO 5] = v`, `[1 A 5]`, `[1..5]` | Initialisation de plage, croissante ou décroissante. |
| `SET/ /S NOM` | Suppression. ⚠️ Le noyau cherche l'indice de la variable à tous les niveaux, puis efface la case de même indice **au niveau courant**. Si la variable est d'un autre niveau, elle survit (✅ trace `vm_A0`, `V7.CPC`) et une autre peut disparaître. La VM ne reproduit pas ce second effet, qui dépend de l'ordre de création des variables. |
| `SET/ /Q NOM` | Question à l'utilisateur (thread console bloquant). |
| `SET/ /ATOUCHE NOM` / `/WKEY NOM` | Attend une touche. |
| `SET/ /TOUCHE NOM` / `/KEY NOM` | Lit le buffer clavier sans bloquer (`\#NULL` s'il est vide). |

Caractères autorisés dans le nom : `# $ & ( ) - . / 0-9 @ A-Z [ \ ] ^ a-z ~`. Tout autre caractère produit l'erreur `AVT_048`.

⚠️ Les erreurs de forme (deux `=`, `/S` avant `=`…) produisent `AVT_048`, `AVT_049` ou `AVT_056` et **n'interrompent pas** le fichier.

### 4.2 Substitution `%NOM%`

✅ `CCP_Rempl_VAR`, `Services.bas:1645-1857`. C'est un balayage caractère par caractère :

- Un `%` ouvre un nom et le `%` suivant le ferme. Un **espace** entre les deux annule l'ouverture : `"100 % sûr"` n'est pas une variable.
- `\%` produit un `%` littéral.
- `%%`, c'est-à-dire un nom vide, est sauté.
- Le nom est mis en majuscules.
  - S'il commence par `CPC.`, il est résolu par `Recherche_Fonction_Var`. Ce sont les **variables système calculées** : `CPC.REP.KRNL`, `CPC.VER.BUILD`, `CPC.VER.DATE`…
  - Sinon, c'est une variable utilisateur, lue par `Gest_variables_LIRE`.
- La valeur `\#NULL` est stockée telle quelle et remplacée par une chaîne vide **à la lecture** (✅ trace S2).
- ⚠️ **Re-scan** : après un remplacement, la lecture reprend **à la position du `%` ouvrant + 1**, donc *à l'intérieur de la valeur insérée*. Les `%X%` contenus dans une valeur sont eux aussi développés, sauf si la valeur commence elle-même par `%` (le premier caractère est sauté). Avec `\#REFORMAT-VAR` (ou `\#VAR-REFORMAT`, `\#REFORMATER-VAR`, `\#VAR-REFORMATER`), le balayage repart du début après chaque remplacement.
- **Variable introuvable** : `CCP_Rempl_VAR` renvoie `_CONTENU_IMPROPABLE` et la ligne **n'est pas exécutée**, avec l'avertissement `AVT_008`. ⚠️⚠️ Elle renvoie ensuite `ERR_009`, qui **arrête le fichier**, comme une commande inconnue (✅ trace `vm_A0`, `V1`, `V2`, `V4` et `V5.CPC`). Dans un `IF/`, cela vaut aussi pour les variables des branches non prises.
  - Exception : si la ligne contient `SI/` ou `IF/` avant `ALORS:` ou `THEN:`, **et** que le « nom » contient `" ` (guillemet + espace), le texte est réinséré tel quel. C'est le cas de `IF/ "100%" == "…%"`.
- ⚠️ Un nom contenant ` A ` ou ` TO ` (initialiseur de tableau) n'est pas lu. Le code réutilise alors le **contenu de la variable précédente** (variable non réinitialisée). Ce bug est à reproduire 🔍.

### 4.3 Niveaux et portée

✅ `Gest_variables_ENREG`, `_Verif` et `_LIRE` (`Services.bas:1871-2420`).

| Niveau | Nom | Clé de comparaison (champs de `Bin()` comparés) |
|---|---|---|
| 1 | Procédure / fonction | kernel + OS + user + PID + TID + nom |
| 2 | Application (fichier) | kernel + OS + user + PID + TID + nom |
| 3 | Utilisateur | kernel + OS + user + nom (sans PID ni TID) |
| 4 | OS | kernel + OS + nom |
| 5 | Kernel | kernel + nom |

- La clé est construite par `STR(Bin(kernel,4)) & STR(Bin(OS,4)) & STR(Bin(user,8)) & STR(Bin(PID,8)) & STR(Bin(TID,12)) & "<-" & NOM`. ⚠️ `Bin(x, n)` **tronque** aux n bits de poids faible, donc les identifiants sont comparés **modulo 16 / 16 / 256 / 256 / 4096**. Des collisions sont possibles. CCPC doit hacher le même tuple tronqué.
- **Lecture et existence** : les niveaux sont parcourus dans l'ordre **5 → 4 → 3 → 2 → 1** (du plus global au plus local). ⚠️ Une variable kernel **masque** donc une variable locale de même nom.
- **Écriture** : si le nom existe déjà à un niveau quelconque (même ordre), on écrase **à ce niveau**. Sinon, on crée au niveau courant (`NIVEAU_CCP`).
- **Niveau courant** : 2 par défaut dans un fichier, 1 pour la première ligne d'une fonction (`si_EXE_FONCTION_NIV_1`). Il est modifié par `CCP/ /SET.LEVEL = n` (ou `/FIX.NIVEAU = n`) jusqu'à la fin de l'exécution du fichier. ⚠️ Le test est `Instr(Param, " = 1")`, donc `= 12` donne le niveau 1.
- ⚠️ **Lecture depuis un niveau plus global** : une variable de niveau inférieur au niveau courant est **introuvable**. Après `CCP/ /SET.LEVEL = 3`, un `%X%` de niveau 2 fait échouer la ligne (✅ trace `vm_A0`, `V6.CPC`). De même, dans une fonction, les paramètres (niveau 1) ne sont lisibles que sur la première ligne du corps, à moins de commencer par `CCP/ /SET.LEVEL = 1` (✅ traces `vm_A0`, `V9.CPC` et `vm_A1`, `W1.CPC`).
- La capacité est de 1 024 variables par niveau (`CpcdosCP_Variable_MAXI`).

---

## 5. Conditions : `IF/` (`SI/`)

✅ `CpcdosCP.bas:8850-9410`.

```
IF/ "<expr1>" <op> "<expr2>" then: [commande] [else: commande]
```

- Les mots-clés `THEN:` et `ALORS:`, `ELSE:` et `SINON:` sont recherchés par `Instr` (insensible à la casse), **même dans les chaînes**. Le `else:` sur la même ligne n'est pris en compte que s'il n'y a qu'**un seul** `then:`.
- **Opérateurs**, encadrés d'espaces : `=` `==` `!=` `N=` `>` `<` `>=` `<=` `~=` (contient) `!~=` `N~=` `!>` `N>` `!<` `N<` `!>=` `N>=` `!<=` `N<=`. Ceux qui suivent `then:` sont ignorés, mais voir le point suivant.
- ⚠️⚠️ **`IF/ "a" == "b" then: SET/ x = y` ne fait rien**, que la condition soit vraie ou fausse, `else:` compris (✅ trace `vm_A3`, `X1.CPC` ligne 51). Le noyau cherche d'abord ` = ` dans **toute la ligne** ; il trouve celui du `SET/`, l'écarte parce qu'il suit `then:`, et ne cherche plus ` == `. Écrire la condition avec ` = ` évite le problème. Il en va de même pour ` N= ` et ` != `, ainsi que pour les autres couples ancien/nouveau. `ccpc` le signale comme erreur : 7 lignes de `bin/` sont concernées (`COPY.CPC` 114 à 117, `Taskmgr.cpc` 164, 222 et 223).
- ⚠️ **Priorité par type et non par position** : `!~=`, `!<=`, `!>=`, `!>`, `!<`, `~=`, `>`, `<`, `<=`, `>=`, `=`, `!=`. Un `" > "` présent **dans une opérande** l'emporte sur `==`.
- **Opérandes** : ce qui précède l'opérateur, pris entre le **premier et le dernier `"`**, et ce qui le suit jusqu'à `then:`, pris de la même façon. Les guillemets internes sont donc conservés. S'il manque des guillemets, l'avertissement `AVT_017` est émis.
- **Typage** : une opérande est « numérique » si **tous** ses caractères sont `0-9`. `-1` et `1.5` sont donc des chaînes. Pour la chaîne vide, `"" == ""` est vrai (✅ trace S2).
  - `=`, `==` : comparaison de chaînes si l'une des deux n'est pas numérique, sinon `Val(a) = Val(b)` : `"01" == "1"` est vrai (✅ trace S2).
  - `!=` : négation exacte de `==` sur les cas testés, `"01" != "1"` est faux (✅ trace S2).
  - `>`, `<`, `>=`, `<=` et leurs négations : **toujours** `Val()`, avec un avertissement si l'opérande n'est pas numérique.
  - `~=` : `Instr(a, b) > 0`, sensible à la casse.
- ⚠️ Un `/F:` placé après `then:` est appelé **avant** le test, même si la condition est fausse (✅ trace `demarrage`, `I0.CPC` ligne 14), car il est remplacé sur la ligne entière (§3, étape 6).
- ⚠️ Sur la ligne d'un `IF/`, le retour de la commande est perdu. `STOP/` et `RETURN/` y sont **sans effet**, ainsi que `GOTO/` après `else:` (✅ trace `demarrage`, `I0.CPC` et `I1.CPC`). Seul `GOTO/` après `then:` fonctionne. Dans `bin/`, les `then: stop/` de `DESKTOP.CPC` (lignes 16 et 17) n'arrêtent rien.
- **Résultats** :

| Cas | Effet |
|---|---|
| Pas de `then:` | Rien. La condition est seulement évaluée. |
| Vrai, commande après `then:` (plus de 3 caractères) | Elle est exécutée. Un `GOTO/` dans cette commande est propagé. Le `else:` est ignoré. |
| Vrai, rien après `then:` | Bloc multiligne (`SI:ALORS`). |
| Faux, avec `else: cmd` | `cmd` est exécutée. |
| Faux, commande après `then:` | Rien (`SI:FAUX`). |
| Faux, rien après `then:` | Bloc multiligne, partie `else:` (`SI:SINON`). |

### 5.1 Blocs multilignes

✅ `CpcdosCP.bas:13982-14080` et `14298-14320`. L'exécuteur gère :

- `PILE_SI[1..64]`, dont chaque case vaut 1 (branche vraie), 2 (branche fausse) ou 3 (attente de la fin) ;
- `Execute_SI` ;
- `NB_Si_Non_Exe`, le compteur des `IF/` multilignes imbriqués dans une branche non exécutée.

Une ligne `else:` (ou `sinon:`) isolée bascule la branche. `End/ if` (ou `Fin/ si`) dépile (`SI:FIN`). Dans une branche non exécutée, un `IF/ … then:` **sans** commande incrémente `NB_Si_Non_Exe`, et un `End/ if` le décrémente.

⚠️ La détection dans les branches sautées est textuelle : `" SI"`/`" IF"` puis `FIN/ `/`END/ `. 🔍 Le cas d'un `End/ function` dans une branche sautée est à tester.

⚠️ Un `GOTO/` **ne vide pas** `PILE_SI`. La trace S6 montre que la boucle s'exécute quand même correctement : à chaque retour, `IF/` empile une nouvelle case et `End/ if` ne dépile que la dernière.

⚠️ **`End/ if` sans `IF/`** : le noyau s'arrête sur la même erreur interne (✅ sonde du 2026-12-22, `VD.CPC`, `CpcdosCP.bas:14348`). Dans la VM, la ligne est sans effet.

⚠️ **Fuite de pile** : chaque sortie de bloc multiligne par `goto/` laisse une case occupée jusqu'à la fin de l'`EXE/`. La pile a 64 cases, et `ARGS.CFG` compile avec `-exx` (contrôle des bornes). À la 65ᵉ case, le noyau **s'arrête** : « Internal runtime error », `CpcdosCP.bas:14334`, erreur 6 (✅ trace `pile_si`). Dans `bin/`, seul `TASKMGR.CPC` a des `goto/` dans un bloc multiligne (lignes 159 et 309). Un `IF/ … then: goto/ X` sur une seule ligne n'empile rien et n'est pas concerné.

---

## 6. Labels et `GOTO/` (`ALLER/`)

✅ `CpcdosCP.bas:13510-13700` et `14322-14330`.

- **Label** : une ligne qui contient `:NOM:`, entre le **premier et le dernier `:`** de la ligne. Le nom doit faire de 2 à 64 caractères, sans espace, `/` ni `\`. Il est mis en majuscules.
- **`GOTO/ NOM`** renvoie `"ALLER/ NOM"`. L'exécuteur cherche alors le label **depuis le début du fichier** (`Position_FIN = 1`), et c'est la **première occurrence** qui gagne.
  - **Avec optimisation** (`Cpcdos_Optimisation > 0`) : une table de **31 labels au maximum** (`Index_Label < _MAX_LABEL`) est remplie par une pré-passe. ⚠️ Au-delà, les labels ne sont pas indexés (🔍 : non testé, car l'optimisation est désactivée par défaut et aucun script de `bin/` ne l'active).
  - **Sans optimisation** : on avance ligne par ligne jusqu'à une ligne contenant `:NOM:`. **Pas de limite** : `L33` et `L35` sont atteints dans un fichier de 35 labels (✅ trace S5).
- Un label introuvable produit `ERR_009` et met fin à l'exécution du fichier.
- Il n'existe **ni `while` ni `for`** : toutes les boucles sont faites avec `GOTO/`.

---

## 7. Fonctions

### 7.1 Déclaration et définition

- `Declare/ nom.pointé(arg1, arg2, …) : LEVEL(n)` enregistre (nom en majuscules, fichier source, nombre d'arguments, niveau, clé) dans `TAB_FONCTION_CCP_*`, qui compte 256 entrées. 🔍 Le handler commence à `:23061`.
- `Function/ nom(args)` … `End/ function` : en exécution normale, le corps est **sauté** (`SI_CEST_FONCTION = 1` jusqu'à `END/ … FUNCTION`).
- `return/ valeur` renvoie `FONCTION-RETOUR:valeur`.
- Le nombre d'arguments est limité à 24 (`_MAX_FONCTION_ARGS`).

### 7.2 Appel `/F:nom(args)`

✅ `Services.bas:1185` (`CCP_Function`) et `CpcdosCP.bas:14100-14125`.

1. Dans un fichier, une ligne contenant `/F:` reçoit le préfixe `##FONCTION=:<fichier source de la fonction>:=##`. Le fichier source est trouvé par `Instr(TAB_NOM(i), UCASE(nom)) > 0`. ⚠️ C'est une **sous-chaîne** : la première entrée qui *contient* le nom gagne. Sans résultat, c'est le fichier courant.
2. `CCP_Function` exécute `EXE/ <fichier> /FN:nom(args)->clé`. Le fichier est **relu entièrement**, puis parcouru jusqu'à une ligne `FUNCTION/` qui contient le nom **et** qui a le même nombre d'arguments (séparés par des virgules).
3. Les paramètres sont posés par `SET/ param = valeur`, au niveau 1, sur la première ligne du corps.
4. Le corps s'exécute jusqu'à `End/ function` ou `return/`.
5. Le texte `/F:nom(args)` est remplacé dans la ligne par la valeur de retour. ⚠️ Comme pour `/C`, **tout ce qui suit `/F:` est perdu** : `commande_Finale = Mid(Commande, 1, Position_Fonction - 4) & retour`.
6. Les arguments vont de la première `(` à la **première** `)`. ⚠️ Une `)` dans un argument casse l'appel.
7. **Substitution des arguments** : ils sont transmis **bruts** (✅ trace S7 : `/FN:ccpc.sonde.echo(%S7_X%)->clé`), découpés aux virgules, puis substitués un par un avec la clé de l'**appelant**. Une virgule contenue dans une valeur ne décale donc pas les arguments.
8. ⚠️ **Nom contenant `CPC.`** (`Instr`, donc n'importe où) : la fonction est traitée comme une fonction **noyau**, et son corps CpcdosC+ n'est jamais exécuté. Si le noyau ne la connaît pas, le retour est vide, sans erreur visible dans la trace (✅ trace S7 : `ccpc.sonde.echo` contient `CPC.`). CCPC doit le signaler.
9. ⚠️ **Fonction introuvable** (nom ou nombre d'arguments) : `ERR_050`. La ligne qui appelle est abandonnée, mais le fichier continue (✅ trace `vm_A3`, `X1.CPC`).
10. ⚠️ **Paramètres résiduels** : les paramètres d'une définition de même nom, examinée puis écartée faute du bon nombre d'arguments, sont posés eux aussi, vides (✅ trace `vm_A3` : `x1.somme(5, 5)` crée `C`).
11. ⚠️ `RETURN/` dans un fichier exécuté par `EXE/` remonte à travers **tous** les fichiers appelants et les arrête (✅ trace `vm_A0`, `VC.CPC`).
12. `EXE/ fichier /FN:nom(%a%)` écrit à la main reçoit des arguments vides : la clé de l'appelant n'est connue que par le `->clé` ajouté par le noyau (✅ trace `lignes_1`).
13. Fonctions noyau `CPC.*` : sans argument, elles passent par `Recherche_Fonction_Var`, sinon par `Recherche_Fonction_CPCDOS`.

---

## 8. Calcul : `/C(expr)`

✅ `Services.bas:1297` (`CCP_Calcul`). Le calcul est une **réécriture de texte** : à chaque tour (1024 au maximum), la fonction prend le groupe de parenthèses le plus interne, calcule **une** opération, réinsère `STR(résultat)` dans l'expression et recommence.

- Le texte est pris **à partir de `/C(`** jusqu'à la fin de la ligne. **Tous les espaces** sont supprimés.
- Opérateurs `+ - * /` et parenthèses. ⚠️ La priorité est **`*`, puis `/`, puis `+`, puis `-`**, et non deux niveaux de deux opérateurs. À opérateur égal, le plus à gauche est calculé d'abord.
  - Vérifié (✅ trace S4) : `2+3*4` = 14, `(2+3)*4` = 20, `10-2-3` = 5.
  - ⚠️ Résultats faux, à reproduire (✅ trace S4) : `10-2+3` = **5** (`2+3` passe d'abord) et `8/4*2` = **1** (`4*2` passe d'abord).
- ⚠️ **Soustraire un négatif est faux** : `5 - -2` donne **5** et non 7 (✅ trace S4). Le code calcule bien 7, puis recolle le `-2` restant.
- ⚠️ **La notation scientifique est relue comme une opération** : `100000000 * 100000000` donne **17** (✅ trace S3). `STR` produit `1e+16`, et le tour suivant calcule `1e` + `16`. Pour la même raison, `1/100000` (`1e-05`) donne **-4** (✅ trace S3).
- ⚠️ Commentaires d'origine : « problème de soustraction d'un nombre négatif » et « impossible de placer du texte APRÈS l'opération ». Le texte qui suit l'expression est absorbé ou perdu.
- Division par zéro : `Inf` ou `NaN`. `VAL` relit ces mots, donc `100 + 12/0` vaut `Inf`. Un `NaN` à gauche d'une opération devient 0 : `(0/0) / 7` vaut 0 (✅ trace `vm_A4`). `-0` s'écrit `0`.
- La sortie utilise le format `STR(double)` de FreeBASIC jusqu'à 16 chiffres significatifs : `10/4` = `2.5`, `1/3` = `0.3333333333333333` (✅ trace S3).

---

## 9. Blocs GUI

🔍 Handlers aux lignes `:4154` (fenêtre) à `:5600`, propriétés `:6547-8750`, `CREATE/` à `:8750`.

```
Window/ nom                     (ou Button/, TextBlock/, TextBox/, PictureBox/, ProgressBar/,
    .prop = "valeur"             CheckBox/, Explorer/, ListBox/)
    IF/ … then: … End/ if        ← une condition est permise dans un bloc
    [@#var] Create/
End/ Window
```

- `.prop = "valeur"` : la valeur est extraite entre guillemets (`get_DonneesQuotesPROP_GUI`).
- `Create/` construit l'objet avec la clé `Nouvelle_Cle_GUI`. `@#var Create/` capture le handle.
- `.event = "<fichier>=MouseClick,Click,KeyEnter"` : le fichier est exécuté sur ces événements.

Vérifié en phase 4 (`tests/phase4`, même résultat sur les deux moteurs) :

- `Window/ /modif:nom` … `@#var .px` lit une propriété. Sur un objet absent, `.handle` peut quand même renvoyer un numéro.
- `.px = "/C(%X% + 1)"` : le calcul est fait, mais le guillemet fermant disparaît (`.px = "22`) et la propriété est refusée (`AVT_065`). Il faut calculer avant, dans une variable.
- Un `/F:nom()` seul sur sa ligne, dont la fonction renvoie une valeur, exécute cette valeur comme une commande : `ERR_009`, et le script s'arrête. Il faut écrire `set/ X = /F:nom()`.
- `return/` dans un fichier lancé par `EXE/ &` arrête aussi l'appelant (cas de `COPY.CPC`).
- Les noms de paramètres ne perdent que leurs espaces de gauche (`Siz_Y , x` donne `SIZ_Y `), sans effet sur la variable.
- ⚠️ `Taskmgr.cpc` ligne 142 s'arrête sur `ERR_009` : `TASKMGR_WIN_HANDLE` est écrite au niveau 2, puis lue après `/set.level = 3` (§4.3). De plus `.handle` y renvoie `0`, valeur que le script prend pour une fenêtre fermée. Sa boucle de rafraîchissement ne tourne donc jamais.

---

## 10. Commande `CCP/`

✅ `CpcdosCP.bas:12061-12458`. Options : `/SET.LEVEL = n` (ou `/FIX.NIVEAU`), `/LANG`, `/PAUSE n` (en secondes, ×10³ pour `doevents`), `/CHANGE:`, `/OPTIMISATION`, `/TEST`, `/DEBUT_SECTION_CRITIQUE` (ou `/BEGIN_CRITICAL_SECTION`), `/FIN_SECTION_CRITIQUE`, `/DISCRETION`, et **`/TRACE`**, ajoutée en phase 0 (§12).

---

## 11. Conséquences pour le compilateur

1. **Reconnaissance de la commande à la compilation.** L'algorithme du §3.1 ne lit que le premier mot. Dès que ce mot est statique, la commande est figée, quel que soit le reste de la ligne.
2. **Lignes avec `%var%`.** Une valeur substituée après le premier mot ne peut pas changer la commande : aucune garde n'est nécessaire. Si le premier mot contient un `%var%`, la ligne passe en `EVAL` (§5.3 d'ARCHITECTURE).
3. **Ordre** `/F:` → `%var%` → `/C(` → commande : il est conservé dans le code généré.
4. **Re-scan** de la substitution : le cas où une valeur contient `%` est détecté et passe par la routine de substitution « exacte », écrite en C et fidèle à `CCP_Rempl_VAR`. Le chemin rapide `CONCAT` n'est utilisé que pour les valeurs sans `%`.
5. **`IF/`** est compilé en `CMP*` puis `JZ` quand les opérandes sont des chaînes littérales ou des `%var%` et que l'opérateur est figé. Si l'opérateur peut venir d'une variable, la ligne passe en `EVAL`.
6. **`GOTO/` et labels** : résolus à la compilation (première occurrence dans le fichier). Aucune limite sur le nombre de labels (§6). La pile `IF/` n'est pas vidée.
7. **Fonctions** : la table est construite au chargement. La résolution par sous-chaîne est reproduite. Le retour **tronque** le reste de la ligne.
8. **`EXE/` sans `&`** est un **appel terminal** : appel, puis fin du fichier appelant (§2). Le code qui suit n'est atteignable que par un label, et CCPC peut le signaler.
9. **`/C()`** : en `compat`, la VM et le pliage de constantes doivent passer par un portage fidèle de `CCP_Calcul`. Un évaluateur classique donnerait d'autres résultats (17, 5). Il n'est utilisable comme chemin rapide que si le résultat est prouvé identique, par exemple pour une seule opération entre opérandes positives dont le résultat s'écrit sans exposant. En `strict`, l'arithmétique est normale.

---

## 12. Mode trace (outil de la phase 0)

Il est activé par :

```
CCP/ /TRACE = 1              (désactivé par CCP/ /TRACE = 0)
```

`CCP/ /TRACE = 2` n'écrit que les variables (`V`). C'est le seul mode où la VM garde son bytecode : avec `= 1`, elle suit chaque ligne une par une.

Le fichier de sortie est `TRACE.LOG`, dans le dossier de `CPCLDR.EXE`. Il contient une ligne par événement, avec des champs séparés par des tabulations. CR, LF et TAB sont échappés en `\r`, `\n` et `\t` :

| Type | Champs | Émis |
|---|---|---|
| `#` | `CCPC-TRACE v1` ou `CCPC-TRACE fin`, `date heure` | À l'activation et à la désactivation. |
| `L` | `fichier` (en majuscules), `n° ligne`, `texte` | Par l'exécuteur `EXE/`, juste avant `CpcdosCP_SHELL` (`CpcdosCP.bas`, boucle de lecture). Le texte peut contenir le préfixe interne `##FONCTION=:<src>:=##` (§7.2). Les lignes sautées (commentaires, branches `IF/` fausses, corps de fonctions) **n'apparaissent pas**. |
| `C` | `commande` (minuscules, telle que reconnue), `niveau`, `ligne finale` | Après la reconnaissance de la commande (§3.1), donc après `/F:`, `%var%` et `/C`. Émis à **chaque** appel de `CpcdosCP_SHELL`, y compris les appels internes du noyau (`SET/ _EXE_PATH_`…). |
| `V` | `niveau effectif`, `NOM`, `valeur` | À chaque écriture de variable (`Gest_variables_ENREG`), quelle qu'en soit la source. |
| `R` | `retour` | Retour non vide d'une ligne exécutée par `EXE/` (`SI:ALORS`, `ALLER/ …`, `FONCTION-RETOUR:…`, `FIX_NIVEAUn`…). |

L'implémentation se trouve dans `_SHELL_Cpcdos_OSx__.CCP_Trace` (`Services.bas`). L'écriture se fait en section critique, comme pour `DEBUG.LOG`, avec un `Open … For Append` à chaque événement. C'est lent, mais réservé au diagnostic. La trace est inactive par défaut et ne coûte alors qu'un test d'entier.

**Procédure de référence :**

1. `make vm-trace SCRIPT=mon_script.CPC` exécute le script dans QEMU et écrit `out/mon_script.trace` (environ 50 s).
2. Pour tracer aussi le démarrage, appeler `tools/vmtrace.py` avec `--boot`.
3. Archiver la trace sous `CCPC/tests/traces/<scénario>.trace`.

La VM émet le même format. `make vm-compare SCRIPT=mon_script.CPC` exécute le script deux fois, ligne par ligne puis en bytecode, et compare les traces entre elles et avec la référence de `CCPC/tests/noyau/` si elle existe (trace de l'interpréteur d'origine, prise avant son retrait) ; `make noyau-test` le fait pour tous les scripts qui ont une référence ; `BOOT=1` y ajoute tout le démarrage ; `DESKTOP=1` fait ce démarrage sans le tracer, pour les scripts qui ouvrent le bureau. Les scripts graphiques et les images qui manquent sur le disque virtuel sont d'abord copiés depuis `bin/` (dans les copies de travail seulement). Les essais graphiques sont dans `tests/phase4` : `G0` (tous les objets ; ajouter `G0B.CPC`) et `G1` à `G6` (bureau, copie, gestionnaire des tâches, fonctions d'`ENV_GUI`). Les dates, les TID et les handles, qui changent à chaque exécution, sont ignorés.

### Points à trancher par les traces

Traces prises sur la VM le 2026-12-21 : `tests/traces/sondes_1.trace` (arrêtée après S5, `EXE/` sans `&`, §2) et `sondes_2.trace` (complète).

Traces prises dans QEMU (`make vm-trace`, aucun montage de disque) :

- `sondes_3` : `SONDES.CPC` complet avec la sonde S7 renommée ;
- `lignes_1` : fins de ligne (`F1.CPC`, `F2.CPC`) ;
- `pile_si` : débordement de `PILE_SI`, jusqu'à l'arrêt du noyau ;
- `demarrage` : démarrage entier, puis `I0.CPC` et `I1.CPC` (`IF/` sur une ligne). Les 41 scripts exécutés sont archivés dans `tests/scripts/`.

| # | Question | État |
|---|---|---|
| 1 | Guillemets dans `SET/ X = "abc"` | ✅ Conservés. |
| 2 | Chaîne vide dans `IF/`, symétrie de `!=` | ✅ `"" == ""` est vrai, `!=` est symétrique. |
| 3 | Format `STR()` dans `/C()` et `SET/ X++` | ✅ Voir §8. `9` devient `10`. |
| 4 | Priorité et négatifs dans `/C()` | ✅ Voir §8, dont plusieurs résultats faux à reproduire. |
| 5 | Plus de 31 labels | ✅ Pas de limite sans optimisation. |
| 6 | `GOTO/` hors d'un bloc `IF/` : état de la pile | ✅ La boucle fonctionne. ✅ Arrêt du noyau à la 65ᵉ sortie (§5.1). |
| 7 | Argument `/F:` contenant `%var%` | ✅ Transmis brut, substitué ensuite avec la clé de l'appelant. ✅ Le retour d'une fonction utilisateur est bien inséré (`sondes_3`). |
| 8 | Commande reconnue au milieu d'un texte (§3.1) | ✅ Non : seul le premier mot compte. |
