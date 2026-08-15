#include "cadre.h"

#include <iostream>
#include <string>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fstream>
#include <sstream>



using namespace std;


	// Constructeur
	Cadre::Cadre() //: m_haut(1), m_large(1), m_titre("")
	{
	//Rien à mettre dans le corps du constructeur, tout a déjà été fait !
	}


	// Destructeur
	Cadre::~Cadre()
	{
	}


//___________________________________________________________________________________

	void Cadre::Effacer()
	{
        printf("\033[2J");		/* Clear the entire screen.		*/
   		printf("\033[0;0f");		/* Move cursor to the top left hand corner */
	}

//___________________________________________________________________________________


	void Cadre::Lignehoriz(int x,int y,int l,char car){
  		int i;
  		printf("\033[0;0f");

  		for(i=0;i<=y;i++) printf("\033[1B");
		for(i=0;i<=x;i++) printf("\033[1C");
		for(i=0;i<=l;i++) cout << car;

	}

//___________________________________________________________________________________


	void Cadre::Lignevert(int x,int y,int l,int car){
  		int i;
  		printf("\033[0;0f");

  		for(i=0;i<=y;i++) printf("\033[1B");
		for(i=0;i<=x;i++) printf("\033[1C");
		for(i=0;i<=l;i++) {
	 		printf("%c",car);
			printf("\033[1B");
	  		printf("\033[1D");
		}
	}

//___________________________________________________________________________________

	void Cadre::Tablo(int x,int y,int l,int h){
		printf("\033[0;0f");

 		Lignehoriz(x+1,y,l-2,'_');
		Lignehoriz(x,y+h,l,'_');
		Lignevert(x,y+1,h-1,'|');
  		Lignevert(x+l,y+1,h-1,'|');
	}

//___________________________________________________________________________________

	void Cadre::Gomme(int x,int y,int l,int h){
		printf("\033[0;0f");


        for (int i = 0; i <= h -1; i++){
            Lignehoriz(x, y+i,l-2,' ');
        }
	}

//___________________________________________________________________________________


	void Cadre::SetTitre(string Titre){
		m_titre = Titre;
		if(Titre.empty()) {
			m_titre = "Non encore nommé !";
		}
		else m_titre = Titre;
	}

//___________________________________________________________________________________


	void Cadre::SetLarge(int Large){
		m_large = Large;
	}

//___________________________________________________________________________________


	void Cadre::SetHaut(int Haut){
		m_haut = Haut;
	}
//___________________________________________________________________________________


	void Cadre::Gotoxy(int x,int y){

		int i;

		printf("\033[0;0f");	//le curseur dans l'angle gauche haut de l'écran

		for(i = 0; i <= x; i++) printf("\033[1C");  //déplacement de x positions à droite
		for(i = 0; i <= y; i++) printf("\033[1B");  //déplace de y positions vers le bas

}


