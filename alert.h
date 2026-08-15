/***************************************************************************
                         alert.h  -  description
     fichier d'entête définissant la classe Alert - Affichage d'une boite
     d'alerte'

                             -------------------

    begin                : Vendredi 21 avril 2017
    copyright            : (C) 2017 by Philippe DESROZIERS
    terminated		 :
    email                : fildes@free.fr

 ***************************************************************************/

#ifndef DEF_ALERT
#define DEF_ALERT


#include <iostream>
#include <string>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>


// =========================== Définition de la classe Cadre ==========================

class Alert {

	private:
	// Attributs privés d'instance



	public:
	// Méthodes accesseurs

  	Alert();
    ~Alert();


	void Effacer();
	void Gotoxy(int x,int y);
	void Lignehoriz(int x,int y,int l,char car);
	void Lignevert(int x,int y,int l,int car);
	void Tablo(std::string libelle);
};

#endif

