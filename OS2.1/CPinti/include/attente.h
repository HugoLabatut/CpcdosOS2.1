#ifndef ATTENTE_H
#define ATTENTE_H

namespace cpinti
{
	/** Part du temps ou le processeur etait arrete, derniere seconde (0 a 1000) **/
	unsigned long attente_repos_pour_mille();

	/** L'horloge avance en continu (faux : par pas de 55 ms) **/
	bool horloge_precise();
}

#endif
