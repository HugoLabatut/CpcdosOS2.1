' Objet graphique en cours de declaration dans un fichier CpcdosC+ : WINDOW/, .title, CREATE/...
'  Une instance par fichier ou fonction en cours d'execution, pour les deux moteurs (CpcdosCP/CCP_IUG.bas)

Type _CCP_IUG__

	public:

		' _CLE_ : cle de l'appelant, NouvelleCle : cle du fichier
		Declare Sub Ouvrir	(byval _CLE_ as double, byval NouvelleCle as double)

		' Cle pour executer une ligne du fichier
		Declare Function Cle_Commande	(byref Buffer_lecture as String, byval Nouvelle_Cle as double) as double

		' Traiter le retour "IUG:..." d'une commande graphique. Buffer_lecture : la ligne d'origine
		'  Retourne 1 si un objet a ete cree avec Nouvelle_Cle, qui servira a ses evenements
		Declare Function Traiter	(byref RetourCCP as String, byref Buffer_lecture as String, byval Nouvelle_Cle as double, byval Niveau_2 as integer, byval Param_1 as integer, byref Param_2 as String, byval Affichage as integer, byref RetourVAR as String) as integer

	private:

		_CLE_                              as double

		Nouvelle_Cle_GUI                   as double
		Nouvelle_OS_ID                     as integer	' OS EN COURS
		Modification_IUG                   as boolean
		Modification_IUG_TID               as double


		' Dernier objet modifie de chaque type : garde sa valeur d'un objet a l'autre
		_INDEX_FENETRE_                    as integer
		_INDEX_BOUTON_                     as integer
		_INDEX_PICTUREBOX_                 as integer
		_INDEX_TEXTBLOCK_                  as integer
		_INDEX_TEXTBOX_                    as integer
		_INDEX_PROGRESSBAR_                as integer
		_INDEX_CHECKBOX_                   as integer
		_INDEX_EXPLORER_                   as integer
		_INDEX_LISTBOX_                    as integer

		IUG_CREATION_FENETRE               as string
		IUG_CREATION_BOUTON                as string
		IUG_CREATION_PICTUREBOX            as string
		IUG_CREATION_TEXTEBOX              as string
		IUG_CREATION_TEXTEBLOCK            as string
		IUG_CREATION_PROGRESSBAR           as string
		IUG_CREATION_CHECKBOX              as string
		IUG_CREATION_EXPLORER              as string
		IUG_CREATION_LISTBOX               as string

		' Proprietes d'identification du Processus hebergeur
		GUI__PROC_PARENT                   as String
		GUI__PID_PARENT                    as integer

		' Proprietes d'identification du Thread executif
		GUI__THREAD_PARENT                 as String
		GUI__TID_PARENT                    as Integer

		' Proprietes d'identification d'Objet graphique hebergeur
		'	Dans le cas si on cree une fenetre --> Son hebergeur sera null
		GUI__Fenetre_PARENT                as String	' Nom de la fenetre hebergeur
		GUI__Index_FNT_PARENT              as Integer	' Index de la fenetre hebergeur
		GUI__Handle_PARENT                 as Integer	' Handle de la fenetre hebergeur

		' Proprietes d'identification de l'Objet concerne
		GUI__Nom                           as String	' Nom de l'objet
		GUI__Index_ENFANT                  as integer	' Index de l'objet
		GUI__Handle                        as integer	' Numero d'Handle de l'objet

		' Proprietes uniques de l'objet concerne
		GUI__PROP_TYPE                     as String
		GUI__DEJA_INITIALISE               as boolean

		GUI__PROP_TITRE                    as String
		GUI__PROP_TITRE_PX                 as Integer
		GUI__PROP_TITRE_PY                 as Integer

		GUI__PROP_TITRE_IMG_ID             as integer
		GUI__PROP_BUFFER_TITRE_IMG_ID      as integer
		GUI__PROP_BUFFER_TITRE_2_IMG_ID    as integer
		GUI__PROP_BUFFER_WIN_IMG_ID        as integer
		GUI__PROP_BUFFER_OMBRE_WIN_IMG_ID  as integer

		GUI__IUG_UPDATER                   as integer
		GUI__THREAD_OK                     as integer
		GUI__PROP_TEXTE                    as String
		GUI__PROP_VALEUR                   as Integer

		GUI__PROP_TYPE_OBJ                 as integer	' Fenetre/Objet normal

		GUI__PROP_TYPE_DESKTOPMODE         as boolean	' Mode bureau

		GUI__PROP_DEPLACABLE               as boolean
		GUI__PROP_SIZEABLE_ANGL            as boolean
		GUI__PROP_PRIORITY                 as integer

		GUI__PROP_MINIMAL_SIZE_X           as Integer
		GUI__PROP_MINIMAL_SIZE_Y           as Integer

		GUI__PROP_MAXIMAL_SIZE_X           as Integer
		GUI__PROP_MAXIMAL_SIZE_Y           as Integer

		GUI__PROP_COLLISION                as boolean
		GUI__PROP_SIZEABLE                 as boolean
		GUI__PROP_REDUCTABLE               as boolean
		GUI__PROP_FERMABLE                 as boolean

		GUI__PROP_TASKBAR                  as integer
		GUI__PROP_No_TASKBAR               as boolean

		GUI__PROP_TYPE_BORDURE             as integer
		GUI__PROP_TYPE_Ombre               as integer
		GUI__PROP_TYPE_Editable            as boolean
		GUI__PROP_TYPE_MultiLignes         as boolean
		GUI__PROP_TYPE_Console             as boolean
		GUI__PROP_TYPE_ContextMenu         as integer
		GUI__PROP_TYPE_Ombre_RVB           as String

		GUI__PROP_OMBRE_PX                 as integer
		GUI__PROP_OMBRE_PY                 as integer

		GUI__PROP_COULEURALPHA             as string
		GUI__PROP_COULEURTITRE             as String
		GUI__PROP_COULEURTEXTE             as String
		GUI__PROP_COULEURFENETRE           as String
		GUI__PROP_COULEURFOND              as String
		GUI__PROP_COULEUR                  as String

		GUI__PROP_EditBar                  as String
		GUI__PROP_EditBar_L                as String

		' APPLICATION ICONE
		GUI__PROP_ICONE                    as String
		GUI__PROP_ICONE_IMG_ID             as integer
		GUI__PROP_ICONE_ORG_IMG_ID         as integer
		GUI__PROP_ICONE_PX                 as Integer
		GUI__PROP_ICONE_PY                 as Integer
		GUI__PROP_ICONE_POS                as Integer
		GUI__PROP_ICONE_TX                 as Integer
		GUI__PROP_ICONE_TY                 as Integer
		GUI__PROP_ICONE_T                  as Boolean

		' APPLICATION FERMETURE
		GUI__PROP_BT_CLOSE                 as String

		GUI__PROP_BT_CLOSE_IMG_ID          as integer
		GUI__PROP_BT_CLOSE_ORG_IMG_ID      as integer

		GUI__PROP_BT_CLOSE_PX              as Integer
		GUI__PROP_BT_CLOSE_PY              as Integer
		GUI__PROP_BT_CLOSE_POS             as Integer
		GUI__PROP_BT_CLOSE_TX              as Integer
		GUI__PROP_BT_CLOSE_TY              as Integer
		GUI__PROP_BT_CLOSE_T               as Boolean

		' APPLICATION AGRANDISSEMENT
		GUI__PROP_BT_SIZEUP                as String
		GUI__PROP_BT_SIZEUP_PX             as Integer
		GUI__PROP_BT_SIZEUP_PY             as Integer
		GUI__PROP_BT_SIZEUP_POS            as Integer
		GUI__PROP_BT_SIZEUP_TX             as Integer
		GUI__PROP_BT_SIZEUP_TY             as Integer
		GUI__PROP_BT_SIZEUP_T              as Boolean

		' APPLICATION RETRECISSEMENT
		GUI__PROP_BT_SIZEDOWN              as String
		GUI__PROP_BT_SIZEDOWN_PX           as Integer
		GUI__PROP_BT_SIZEDOWN_PY           as Integer
		GUI__PROP_BT_SIZEDOWN_POS          as Integer
		GUI__PROP_BT_SIZEDOWN_TX           as Integer
		GUI__PROP_BT_SIZEDOWN_TY           as Integer
		GUI__PROP_BT_SIZEDOWN_T            as Boolean

		' APPLICATION REDUCTION
		GUI__PROP_BT_REDUCT                as String
		GUI__PROP_BT_REDUCT_PX             as Integer
		GUI__PROP_BT_REDUCT_PY             as Integer
		GUI__PROP_BT_REDUCT_POS            as Integer
		GUI__PROP_BT_REDUCT_TX             as Integer
		GUI__PROP_BT_REDUCT_TY             as Integer
		GUI__PROP_BT_REDUCT_T              as Boolean

		GUI__PROP_IMGTITRE                 as String

		GUI__PROP_IMAGE                    as String
		GUI__PROP_IMAGE_ANCIEN             as String

		GUI__PROP_IMAGE_ID                 as Integer
		GUI__PROP_IMAGE_prog_ID            as Integer
		GUI__PROP_IMAGE_fond_ID            as Integer
		GUI__PROP_IMAGE_ORG_ID             as Integer

		GUI__PROP_IMG_BUFFER_ID            as integer
		GUI__PROP_IMG_SELECTEUR_ID         as integer
		GUI__PROP_IMG_SCROLL_ID            as integer
		GUI__PROP_SCROLLING_Y              as integer
		GUI__PROP_Mode_Affichage           as integer

		GUI__PROP_IMAGE_SURVOLE_ID         as Integer
		GUI__PROP_IMAGE_SURVOLE_ORG_ID     as Integer

		GUI__PROP_IMAGEPTR                 as ANY PTR
		GUI__PROP_IMAGEPTR_ORG             as ANY PTR
		GUI__PROP_IMAGEPTR_ANCIEN          as ANY PTR
		GUI__PROP_BIT_ORG                  as integer

		GUI__PROP_UPDATER                  as integer

		GUI__PROP_CONTENEUR_COMPLET        as boolean
		GUI__PROP_ALPHA_MODE               as integer
		GUI__PROP_BLURRY_MODE              as integer
		GUI__PROP_SURBRILLE                as integer

		GUI__PROP_FOND_COULEUR             as boolean

		GUI__PROP_CTX                      as integer

		GUI__PROP_AUTOSIZE                 as integer

		GUI__PROP_PX                       as Integer
		GUI__PROP_PY                       as Integer
		GUI__PROP_TX                       as Integer
		GUI__PROP_TY                       as Integer
		GUI__PROP_TTITRE                   as Integer

		GUI__PROP_EVENEMENT                as String
		GUI__PROP_EVENEMENT_DISPO          as String

End Type
