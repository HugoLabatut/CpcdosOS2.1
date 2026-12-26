
' CCPC : machine virtuelle CpcdosC+ (libccpc.a), voir CCPC/ARCHITECTURE.md
'
'  ccpc_k_* : fonctions de la VM appelees par le noyau	(CCPC/src/kernel/glue.c)
'  ccpc_h_* : fonctions du noyau appelees par la VM		(CpcdosCP/CCPC.bas)
'  Le parametre _SORTIE_ se remplit avec ccpc_k_put().

' CpcdosCP_SHELL() recoit "_CCPC_LIGNE_PRETE - Param_1" a la place de Param_1 quand
'  la VM lui confie une ligne deja substituee, calculee et tracee
#define _CCPC_LIGNE_PRETE		-100000

Extern "C" lib "ccpc"

	declare function ccpc_k_init		() as integer
	declare sub 	 ccpc_k_put			(_SORTIE_ as any ptr, Texte as CONST ZString ptr, Taille as integer)

	' Executer les parametres d'un EXE/. 0 : a faire par le noyau (programme, thread, fonction CPC.*)
	declare function ccpc_k_exe			(Param as CONST ZString ptr, _CLE_ as double, Niveau as integer, Meme_Cle as integer, Param_1 as integer, Param_2 as CONST ZString ptr) as ZString ptr
	declare sub 	 ccpc_k_trace		(Mode_Trace as integer)
	declare sub 	 ccpc_k_engine		(Moteur as integer) ' SHELLCCP.MOTEUR_VM

	' Variables, communes aux deux moteurs
	declare function ccpc_k_set			(Nom as CONST ZString ptr, Donnees as CONST ZString ptr, Taille as integer, Niveau as integer, _CLE_ as double) as integer
	declare function ccpc_k_get			(Nom as CONST ZString ptr, Niveau as integer, _CLE_ as double, Donnees as ZString ptr ptr) as integer
	declare function ccpc_k_delete		(Nom as CONST ZString ptr, Niveau as integer, _CLE_ as double) as integer
	declare function ccpc_k_level		(Nom as CONST ZString ptr, _CLE_ as double) as integer

	declare function ccpc_k_nth			(Niveau as integer, Numero as integer, Nom as ZString ptr ptr) as integer ' taille, -1 a la fin

	' Copie de la table des fonctions du noyau
	declare sub 	 ccpc_k_declare		(Index as integer, Nom as CONST ZString ptr, Nombre_Args as integer, Niveau as integer, Source as CONST ZString ptr)

	' TID unique pour un fichier execute par l'interpreteur
	declare function ccpc_k_tid_new		(_CLE_ as double) as integer
	declare sub 	 ccpc_k_tid_end		(TID as integer, Conserver as integer)

	' Battements d'horloge du BIOS (55 ms)
	declare function ccpc_k_tick		() as integer

	' lignes, exact, replis, commandes, appels, fichiers, octets
	declare sub 	 ccpc_k_stats		(Valeurs as uinteger ptr)
End Extern

' Compare sans copier : un litteral passe par son adresse
declare function CCP_strcmp cdecl alias "strcmp" (A as CONST ZString ptr, B as CONST ZString ptr) as integer
