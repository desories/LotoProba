// Compiler avec g++ (11 ou 14 ou 17 ou 20)
// cls;g++ --std=c++20 -Wall main.cpp alert.cpp cadre.cpp loto.cpp -o monloto

//               OU BIEN

// Compilier avec le programme SCons :
// Construire fichier "SConstruct" contenant ces lignes :

// env=Environment(CPPPATH='/usr/include/c++/',
//                CPPDEFINES=[],
//                LIBS=[],
//                SCONS_CXX_STANDARD="c++14"
//                )
//
// env.Program(['main.cpp', 'loto.cpp', 'loto.h', 'cadre.cpp', 'cadre.h', alert.cpp', alert.h])
//
//
// Sauvegarder ce fichier SConstruct dans le répertoire contenant les fichiers cpp.
// Lancer la programmation depuis la console avec "scons"


   	#include <iostream>
   	#include <string>
   	#include <fstream>
   	#include <sstream>
	#include <termios.h>

	#include "cadre.h"
	#include "loto.h"
	#include "alert.h"

	int choix();
	char getch();
	std::string frenchdate(void);
	
	using namespace std;

//================================= fonction main() ==================================

int main() {

	system("clear");
	string nomFich = "loto.csv";
	string nomArch = "loto-archive.csv";
	string content;
	string nomFichance = "chance.csv";
	string nomArchance = "chance-archive.csv";
	string chance;
	string nomFichsort = "sorties.csv";
	string nomArchsort = "sorties-archive.csv";
	string sort;
	
	Loto monloto;

	// Pour initialisation au départ de toutes les données 
	
	monloto.Recup();
	monloto.Ouvrir(nomFich,nomArch,nomFichance,nomArchance,nomFichsort,nomArchsort);
	monloto.Init();
	
	int ch;
	int done = 0; // cause de l'erreur (=3)


   	while (!done)
	{
		system("clear");
		ch = choix();
		if (ch > 47 && ch < 52) ch = ch -'0';
			
		switch (ch)
		{
			case 1:
			system("clear");
			monloto.Saisie(nomFich,nomFichance,nomFichsort);	
			system("clear");
			monloto.SetNumsorti();	
			system("clear");
			monloto.TestNumsorti();
			system("clear");			
			monloto.Misajour();	
			system("clear");			
			break;

			case 2:		    
			monloto.Calcule();
			cin.get();
			break;

			case 3:
			monloto.Sauver(nomFich,nomFichance,nomFichsort);
			break;

			case 'Q':
              		case 'q':
			system("clear");
            		done = 1;
			exit(0);
			break;

			default:
	 		break;
		}
  	}
}


//============================= fonction choix() ==================================

int choix(){

	Cadre VueSaisie;

	int depx = 7; // Point de départ horizontal du tracé du tablo
	int depy = 2; // Point de départ vertical du tracé du tablo

	VueSaisie.SetLarge(60); // l
	VueSaisie.SetHaut(15);   // h
	VueSaisie.SetTitre(" CHOIX DES OPERATIONS "); // titre

	int sizetitre = VueSaisie.GetTitre().size();
	int xtitre = (VueSaisie.GetLarge() - sizetitre)/1.3;//2

	//system("clear");
	VueSaisie.Effacer();

	VueSaisie.Gotoxy(xtitre-2,depy-1);
	cout << VueSaisie.GetTitre();


	VueSaisie.Tablo(depx,depy,VueSaisie.GetLarge(),VueSaisie.GetHaut());
	// Vue.Tablo(depx,depy,l,h);

	VueSaisie.Gotoxy(12,6);	
	cout << "   - Saisie dernier tirage     - 1" << endl;
	VueSaisie.Gotoxy(12,8);	
	cout << "   - Affichage des probalités  - 2" << endl;
	VueSaisie.Gotoxy(12,10);	
	cout << "   - Sauvegarde des données    - 3" << endl;
	VueSaisie.Gotoxy(12,13);	
	cout << "   - Terminer le programme     - Q ou q" << endl;	
	

	int n = (int) getch();

	return n;
	

}



