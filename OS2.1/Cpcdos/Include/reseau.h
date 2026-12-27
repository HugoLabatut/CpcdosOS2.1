/*  Threads du reseau (Network/RES_Thrd.cpp), demarres par Network/Reseau.cpp */

#ifndef RESEAU_H
#define RESEAU_H

#include "noyau.h"

typedef _STRUCT_THREAD_Cpcdos_OSx__ ThreadFB;
typedef int32_t (*FonctionThread)(ThreadFB&);

// Declares dans types.h
// Client_THREAD  : ARG_1 port, ARG_2 adresse (ChaineFB*), ARG_3 type, ARG_4 case du client
// Serveur_THREAD : ARG_1 nombre de clients, ARG_2 port, ARG_3 case du serveur, ARG_4 type, ARG_5 TID de sa console ou 0

// Types de connexion (_SRV_TCP...), les memes que dans CPinti/network
enum TypeServeur { SRV_TCP = 1, SRV_UDP = 2, SRV_TCP_CCP = 3, SRV_TCP_TELNET = 4, SRV_TCP_ECHO = 5, SRV_UDP_ECHO = 6 };
enum TypeClient  { CLIENT_TCP = 1, CLIENT_UDP = 2 };

#endif
