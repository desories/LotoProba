
#include <iostream>
#include <string>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#include "alert.h"


using namespace std;

	// Constructeur
	Alert::Alert() 
	{
	//Rien à mettre dans le corps du constructeur, tout a déjà été fait !
	}


	// Destructeur
	Alert::~Alert()
	{
	}


//___________________________________________________________________________________

	void Alert::Effacer()
	{
    	printf("\033[2J");		/* Clear the entire screen.		*/
   		printf("\033[0;0f");		/* Move cursor to the top left hand corner */
	}

//___________________________________________________________________________________

	
	void Alert::Lignehoriz(int x,int y,int l,char car){
  		int i;
  		printf("\033[0;0f");		
		
  		for(i=0;i<=y;i++) printf("\033[1B");
		for(i=0;i<=x;i++) printf("\033[1C");	
		for(i=0;i<=l;i++) cout << car;
		
	}

//___________________________________________________________________________________


	void Alert::Lignevert(int x,int y,int l,int car){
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


	void Alert::Gotoxy(int x,int y){

		int i;
	
		printf("\033[0;0f");	//le curseur dans l'angle gauche haut de l'écran
	
		for(i = 0; i <= x; i++) printf("\033[1C");  //déplacement de x positions à droite
		for(i = 0; i <= y; i++) printf("\033[1B");  //déplace de y positions vers le bas

}

//___________________________________________________________________________________


void Alert::Tablo(string libelle){
		
		int longlib = libelle.size();		

		int x = 15;
		int y = 4;
		int l = longlib+2; 
		int h = 6;	

		Effacer();
		
		Lignehoriz(x,y,l,'*');
		Lignehoriz(x,y+h,l,'*');
		Lignevert(x,y,h,'*');
  		Lignevert(x+l,y,h,'*');
		
		Gotoxy(17,7);
		cout << libelle;
		Gotoxy(0,13);
			
		//cin.get();
		//sleep(2);
		//Effacer();
		
		
		exit(0);

	}


// __________________________________________________________________________________



