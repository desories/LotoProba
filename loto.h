/***************************************************************************
                          Loto.h  -  description
     fichier d'entête définissant la classe Loto- Gestion et probabilités
     sorties des tirages du loto national

                             -------------------
    
    begin                : Vendredi 21 avril 2017
    copyright            : (C) 2017 by Philippe DESROZIERS
    terminated		 : 
    email                : fildes@free.fr

 ***************************************************************************/



#ifndef DEF_LOTO
#define DEF_LOTO

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "cadre.h"
#include "alert.h"

using namespace std;

// Définition de la classe Loto

class Loto {

	private:	
	// Attributs privés d'instance	
	string m_content;  // string contenant l'ensemble des données des tirages (bufptr en c_str)
	string m_chance;   // string contenant l'ensemble des données des tirages chance(chanptr en c_str)
	string m_sort;     // string contenant l'ensemble des données des sorties (sortptr en c_str)
	string *m_element; // tableau m_element
	string m_sorties;  // string contenant dernier tirage
	int m_numsorti[6]; // tableau numérique du dernier tirage


	public:
		
  	Loto();      // Constructeur
  	~Loto();     // Destructeur

	void Ouvrir(string nomFich,
				  string nomArch,
				  string nomFichance, 
				  string nomArchance,
				  string nomFichsort,
				  string nomArchsort);
				  
	int SetNumsorti();
	void TestNumsorti();
	int GetNumSorti() const {return *m_numsorti;}
	
	int srtnum[20000]; //5000
	int num[5000]; 
	int chnum[5000]; 
	
	char tmp[200];
	char chmp[100];	
	char srmp[100]; //200

	void Init();
	void Recup();
	//string Saisie(string nomFich,string nomFichance,string nomFichort);
	void Saisie(string nomFich,string nomFichance,string nomFichort);
	void Sauver(string nomFich,string nomFichance,string nomFichort);
	void Calcule();
    void SetContent(string content);
	void SetChance(string chance);
	void SetSort(string sort);
	void Misajour();
	void Test1();

	struct lotostat{
		int numero;
		int reussite;
		int formactuel;		
		int ecartmaxi;
		int ecartactuel;
		float note;
		}tirage[50]; 

	struct chancestat{
		int numero;
		int reussite;
		int formactuel;		
		int ecartmaxi;
		int ecartactuel;
		float note;
		}tirchance[11]; 

	struct sortiestat{
		int numeroun;
		int numerodeux;
		int numerotrois;		
		int numeroquatre;
		int numerocinq;
		int numerochance;
		}tirsort[1500]; 


};

#endif
