#include "commande.h"

// Moteur/SHELL CpcdosC+ -

// Par Sebastien FAVIER
// Reecriture le 23/01/2017
// Mise a jour le 07/03/2019

int32_t Shell_THREAD(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	// ============= PUBLIC VARIABLES =============
	uint32_t _PID = thread_struct.PROC_ID;
	uint32_t _TID = thread_struct.THREAD_ID;
	uint32_t _USERID = thread_struct.USER_ID;
	uint32_t _OSID = thread_struct.OS_ID;
	uint32_t _KERNEL_ID = thread_struct.KERNEL_ID;

	// **** Recuperer les arguments d'entre ****
	Chaine _ARG_1 = prendre_argument(thread_struct.ARG_1);
	// Dim _ARG_2 as double 			= cast(double, thread_struct.ARG_2)
	int32_t _ARG_3 = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_3));
	int32_t _ARG_4 = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_4));
	Chaine _ARG_5 = prendre_argument(thread_struct.ARG_5);

	double Nouvelle_Cle = noyau().Generer_cle(_KERNEL_ID, _OSID, _USERID, _PID, _TID);
	// ============= PUBLIC VARIABLES =============

	uint32_t Etat_Thread = 0;
	bool EN_VIE = true;

	while (EN_VIE)
	{
		Etat_Thread = cpinti::gestionnaire_tache::cpinti_etat_thread(1, thread_struct.PROC_ID, thread_struct.THREAD_ID);

		if (Etat_Thread == noyau().__ARRETE)	// Arreter le thread
		{
			EN_VIE = false;
			break;
		}
		if (Etat_Thread == noyau().__EN_ARRET)	// Arreter le thread
		{
			EN_VIE = false;
			break;
		}
		if (Etat_Thread == noyau().__EN_PAUSE)	// Mettre en pause/Sauter le code
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_ATTENTE)	// Mettre en pause/Sauter le code
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_EXECUTION)	// Executer le thread normalement
		{

			{
				// ********* D E B U T  *********

				// CPCDOS_INSTANCE.En_Charge(true)
				ccp().CpcdosCP_SHELL(Chaine(_ARG_1), Nouvelle_Cle, _ARG_3, _ARG_4, Chaine(_ARG_5));
				// CPCDOS_INSTANCE.En_Charge(false)

				EN_VIE = false;

				// ********* F I N  *********

			}
		}

		ceder(0);
	}

	return noyau().__THREAD_OK;
}

int32_t Wrapper_THREAD(_STRUCT_THREAD_Cpcdos_OSx__& thread_struct)
{
	// ============= PUBLIC VARIABLES =============

	double CLE = noyau().Generer_cle(thread_struct.KERNEL_ID, thread_struct.OS_ID, thread_struct.USER_ID, thread_struct.PROC_ID, thread_struct.THREAD_ID);

	// **** Recuperer les arguments d'entre ****
	int32_t ARG_CP = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_CP));	// Function ID
	Chaine _ARG_1 = prendre_argument(thread_struct.ARG_1);	// argument 1
	int32_t _ARG_2 = static_cast<int32_t>(reinterpret_cast<uint32_t>(thread_struct.ARG_2));	// argument 2
	void* _ARG_3 = thread_struct.ARG_3;	// argument 3
	void* _ARG_4 = thread_struct.ARG_4;	// argument 4
	void* _ARG_5 = thread_struct.ARG_5;	// argument 5

	// ============= PUBLIC VARIABLES =============

	uint32_t Etat_Thread = 0;
	bool EN_VIE = true;

	while (EN_VIE)
	{
		Etat_Thread = cpinti::gestionnaire_tache::cpinti_etat_thread(1, thread_struct.PROC_ID, thread_struct.THREAD_ID);

		if (Etat_Thread == noyau().__ARRETE)	// Arreter le thread
		{
			EN_VIE = false;
			break;
		}
		if (Etat_Thread == noyau().__EN_ARRET)	// Arreter le thread
		{
			EN_VIE = false;
			break;
		}
		if (Etat_Thread == noyau().__EN_PAUSE)	// Mettre en pause/Sauter le code
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_ATTENTE)	// Mettre en pause/Sauter le code
		{
			ceder(10000);
			continue;
		}
		if (Etat_Thread == noyau().__EN_EXECUTION)	// Executer le thread normalement
		{

			{
				// ********* D E B U T  *********

				Exec_WRAPPER(ARG_CP, CLE, _ARG_1, _ARG_2, _ARG_3, _ARG_4, _ARG_5);

				EN_VIE = false;

				// ********* F I N  *********

			}
		}

		ceder(0);
	}

	return noyau().__THREAD_OK;
}
