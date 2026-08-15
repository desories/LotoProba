/***************************************************************************
                          cadre.h  -  description
     fichier d'entête définissant la classe Cadre - réalisation et affichage
     d'un cadre

                             -------------------

    begin                : Vendredi 21 avril 2017
    copyright            : (C) 2017 by Philippe DESROZIERS
    terminated		 :
    email                : fildes@free.fr

 ***************************************************************************/

#ifndef DEF_CADRE
#define DEF_CADRE


#include <iostream>
#include <string>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fstream>
#include <sstream>


// =========================== Définition de la classe Cadre ==========================

class Cadre {

	private:
	// Attributs privés d'instance
	int m_haut;
	int m_large;
	std::string m_titre;
	

	public:
	// Méthodes accesseurs

  	Cadre();
    ~Cadre();

  	
	std::string GetTitre() const {return m_titre;}	
	int GetLarge() const {return m_large;}
	int GetHaut() const {return m_haut;}
	void SetTitre(std::string Titre);	
	void SetLarge(int);
	void SetHaut(int);
	void Effacer();
	void Gotoxy(int x,int y);
	void Lignehoriz(int x,int y,int l,char car);
	void Lignevert(int x,int y,int l,int car);
	void Tablo(int x,int y,int l, int h);
	void Gomme(int x,int y,int l, int h);
	
};

#endif

