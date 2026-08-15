/***************************************************************************
                          loto.cpp  -  description
     fichier d'implémentation définissant la classe Loto - Gestion et suivi
	 des probabilités Loto'

                             -------------------

	Compiler avec : 
    cls;g++ -Wall -I/usr/include/x86_64-linux-gnu -L/usr/lib/x86_64-linux-gnu -Wl,--no-as-needed -lcurl -std=c++20 cadre.cpp alert.cpp main.cpp lotodefinit.cpp -o lotodef


    begin                : Mardi 16 mai 2026
    copyright            : (C) 2026 by Philippe DESROZIERS
    terminated		 :
    email                : philippe.desroziers@gmail.com

 ***************************************************************************/

#include "loto.h"
#include "alert.h"
#include "cadre.h"
#include <cstring>
#include <string.h>
#include <iostream>
#include <limits>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <cmath>
#include <termios.h>

#include <time.h>
#include <fcntl.h>
#include <fstream>
#include <sstream>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <curl/curl.h>


char getch(void);


using namespace std;


	char bufptr[20000];
	char chanptr[2000];
	char sortptr[20000];
	

	string jour = "";
	string ext = "";
    string buf = "";
    string bufchance = "";
	string dersort[] = {"","","","","",""};

	string nomfichdate = "savedate.txt";

	//char tmp[200];            // déclarés dan loto.h
	//char chmp[100];	
	//char srmp[100]; //200
	
	int i,j;
    int n;
	size_t nb;	
	int lg;
	unsigned long tir = 0;	
	
	int longnum = 0;
	int lenentete = 0;

	bool numextrait = false;

	Cadre general;



// _________________________________________________________________________________________________


Loto::Loto() // Constructeur
{

	m_content = "";
	m_chance = "";
	m_sort = "";
	m_sorties = "";

}


Loto::~Loto() // Destructeur
{
}

// _______________________________________SETCONTENT___________________________________________________


void Loto::SetContent(string content)
{
	m_content = content;
	
}

// _______________________________________SETCHANCE___________________________________________________


void Loto::SetChance(string chance){
	
	m_chance = chance;
}

// _______________________________________SETSORT___________________________________________________


void Loto::SetSort(string sort){
	
	m_sort = sort;
}



 
                             /*##################################*/



//*************************************************************************************************
//***************************************** RECUPERER *********************************************
//*************************************************************************************************


/////////////////////////////////


size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* output) {
    size_t totalSize = size * nmemb;
    output->append(static_cast<char*>(contents), totalSize);
    return totalSize;
}

/////////////////////////////////


void Loto::Recup() {

	//========= ADRESSE SITE LA FRANCAISE DES JEUX ==========

	//std::string jour;
    std::string num;
    std::string adresse;

    char s[100];
    char st[15];
    char sjn[5];
    int rc,rd,rn;
    int nd;

	cout << "\n===== EXTRACTION DE LA COMBINAISON GAGANTE DU SITE FDJ =====" << endl << endl;


    time_t temp;
    struct tm *timeptr = localtime(&temp);

    temp = time(NULL);
    timeptr = localtime(&temp);

	setlocale(LC_ALL, "");
    rc = strftime(s,sizeof(s),"%A-%d-%B-%Y", timeptr);
    rd = strftime(st,sizeof(st),"%A", timeptr);
    rn = strftime(sjn,sizeof(sjn),"%d", timeptr);

	int hr = timeptr->tm_hour;	//heure courante
	

	cout << "\nDate du jour : " << s << " ***** Heure = " << hr << endl << endl;

    if (strcmp(st,"jeudi") == 0){
        rc = strftime(s,sizeof(s),"%B-%Y", timeptr);
         jour = "mercredi-";
        nd = atoi(sjn);
        nd-=1;
        num = std::to_string(nd);
        //std::string num(sjn);
        jour.append(num);
        jour.append("-");
        jour.append(s);
        cout << "nom du jour = " << jour.c_str() << endl;
        //ui->dateEdit->setText(jour.c_str());
    }
    if (strcmp(st,"vendredi") == 0){
        rc = strftime(s,sizeof(s),"%B-%Y", timeptr);
        jour = "mercredi-";
        nd = atoi(sjn);
        nd-=2;
        num = std::to_string(nd);
        //std::string num(sjn);
        jour.append(num);
        jour.append("-");
        jour.append(s);
        cout << "nom du jour = " << jour.c_str() << endl;
        //ui->dateEdit->setText(jour.c_str());
    }
    if (strcmp(st,"dimanche") == 0){
        rc = strftime(s,sizeof(s),"%B-%Y", timeptr);
        jour = "samedi-";
        nd = atoi(sjn);
        nd-=1;
        num = std::to_string(nd);
        //std::string num(sjn);
        jour.append(num);
        jour.append("-");
        jour.append(s);
        cout << "nom du jour = " << jour.c_str() << endl;
        //ui->dateEdit->setText(jour.c_str());
    }
    /*if (strcmp(st,"lundi") == 0){
        rc = strftime(s,sizeof(s),"%B-%Y", timeptr);
        jour = "samedi-";
        nd = atoi(sjn);
        nd-=2;
        num = std::to_string(nd);
        //std::string num(sjn);
        jour.append(num);
        jour.append("-");
        jour.append(s);
        cout << "nom du jour = " << jour.c_str() << endl;
        //ui->dateEdit->setText(jour.c_str());
    }*/
    if (strcmp(st,"mardi") == 0){
        rc = strftime(s,sizeof(s),"%B-%Y", timeptr);
        jour = "lundi-";
        nd = atoi(sjn);
        nd-=1;
        num = std::to_string(nd);
        //std::string num(sjn);
        jour.append(num);
        jour.append("-");
        jour.append(s);
        cout << "nom du jour = " << jour.c_str() << endl;
        //ui->dateEdit->setText(jour.c_str());
    }
	
	else if (strcmp(st,"lundi") == 0){
		if(hr >= 20){	
        	rc = strftime(s,sizeof(s),"%A-%d-%B-%Y", timeptr);
        	jour = s;
        	//ui->dateEdit->setText(jour.c_str());
			cout << "nom du jour = " << jour.c_str() << endl;
		}
		else {
			cout << "\n\n         ******** VEUILLEZ ATTENDRE 20H !! *********" << endl << endl;
			getch();
			general.Effacer();
			exit(0);
		}
    }

    else if (strcmp(st,"mercredi") == 0){
		if(hr >= 20){	
        	rc = strftime(s,sizeof(s),"%A-%d-%B-%Y", timeptr);
        	jour = s;
        	//ui->dateEdit->setText(jour.c_str());
			cout << "nom du jour = " << jour.c_str() << endl;
		}
		else {
			cout << "\n\n         ******** VEUILLEZ ATTENDRE 20H !! *********" << endl << endl;
			getch();
			general.Effacer();
			exit(0);
		}
    }

	else if (strcmp(st,"samedi") == 0){
		if(hr >= 20){	
        	rc = strftime(s,sizeof(s),"%A-%d-%B-%Y", timeptr);
        	jour = s;
        	//ui->dateEdit->setText(jour.c_str());
			cout << "nom du jour = " << jour.c_str() << endl;
		}
		else {
			cout << "\n\n         ******** VEUILLEZ ATTENDRE 20H !! *********" << endl << endl;
			getch();
			general.Effacer();
			exit(0);
		}
    }



	//================= CONNEXION AU SITE ===================

    
    CURL* curl;
    CURLcode res;
    std::string Content;


    curl = curl_easy_init();
    if (curl) {
        adresse = "https://www.fdj.fr/jeux-de-tirage/loto/resultats/";
        adresse =  adresse + jour;  // + s
        //const char* url = adresse.c_str();
        //adresse = "https://www.fdj.fr/jeux-de-tirage/loto/resultats/lundi-10-aout-2026";
        const char* url = adresse.c_str();
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &Content);
		curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);  // Redirections
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "curl/7.88.1");  // Certains sites bloquent sans User-Agent


        // En-têtes HTTP
        struct curl_slist *headers = NULL;
        headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0 (X11; Linux x86_64; rv:140.9) Gecko/20100101 Firefox/140.9");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        // Gérer la compression
        curl_easy_setopt(curl, CURLOPT_ACCEPT_ENCODING, "");

        // Exécuter la requête
        res = curl_easy_perform(curl);

        if (res != CURLE_OK) {
            std::cerr << "Erreur lors du téléchargement : " << curl_easy_strerror(res) << std::endl;
        }
		else std::cout << "Taille finale de la page : " << Content.size() << " octets" << std::endl;


        // Nettoyage
        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);

    }
    // Utilisez maintenant la variable Content qui contient le contenu téléchargé
    //std::cout << "Contenu téléchargé : " << std::endl;
    //std::cout << Content << std::endl << "////////////////////////////////////////////////////////////////" << endl << endl;

	/*==================== CALCUL DES OFFSETS ====================

	
    string tagDebut = "combinaison gagnante ";
    string tagFin = "numéro chance"; // est le

    int debut = 0;cls


    debut = Content.find(tagDebut)+1;		// debut = 1ere lettre du tagDebut
    cout << "\ndebut = " << debut << endl << endl;

    int ldeb = tagDebut.length()-1;
    cout << "longueur du tagDebut = " << ldeb << endl;

    // Calcul du départ du comptage vers le 1er numéro de la combinaison sortie
    for(i = 0;i <= ldeb;i++){
        cout << tagDebut.at(i);
    }
    i = debut + i; // i = départ du comptage
    i--;

    while(!(isdigit(Content.at(i)))) i++;
    cout << "\n\n1er chiffre de la combinaison = " << Content.at(i) << endl << endl;

    while((isdigit(Content.at(i))) || (Content.at(i) == '-')) {
        buf += Content.at(i);
        i++;
    }
    cout << "\nbuf = " << buf << endl << endl;

    while(!(isdigit(Content.at(i)))) i++;
    cout << "\n\n1er chiffre du n° chance = " << Content.at(i) << endl << endl;

    buf+= "-";

    while(isdigit(Content.at(i))){
        bufchance += Content.at(i);
        i++;
    }

    cout << "bufchance = " << bufchance << endl << endl;
	*/


	//==================== CALCUL DES OFFSETS VERSION MODIFIEE ====================

	//cout << "Content = " << Content << endl << endl;

    //string tagDebut = "lg:heading5";    //"<span class=\"relative heading4 lg:heading5\">";
	string tagDebut = "lg:heading5\">";

    //int debut = 0;

    int debutentete = 0;
    string subContent = Content;
    debutentete = subContent.find(tagDebut)+1;

    for(int g =0;g<=5;g++){

        debutentete = subContent.find(tagDebut)+1;		//   +1   debutentete = emplacement de la 1ere lettre du tagDebut
        
        int ldeb = tagDebut.length()-1;  // -1

        // Calcul du départ du comptage vers le 1er numéro de la combinaison sortie
        for(i = 0;i <= ldeb;i++){
            //cout << tagDebut.at(i);
        }
        i = debutentete + i; // i = départ du comptage
        i--;
        

        while(!(isdigit(subContent.at(i)))) i++;
        //cout << "\nIndice dans le fichier = " << i << " et 1er chiffre de la combinaison = " << subContent.at(i) << endl << endl;

        while(isdigit(subContent.at(i))) {
            if(g < 5) {
                buf += subContent.at(i);
				dersort[g] += subContent.at(i);
            }
            else {
				bufchance += subContent.at(i);		
				dersort[g] += subContent.at(i);
			}
            i++;
        }

        debutentete = i;
        lenentete = (subContent.length()-1) - debutentete;
        subContent = subContent.substr(debutentete,lenentete); //Content

        if(g < 5) buf+= "-";
    }

    cout << "\nCombinaison du tirage = " << buf  << endl;
    cout << "\nNuméro chance = " << bufchance << endl << endl;

    buf += bufchance;
    cout << "Combinaison complète = " << buf << endl << endl;

	//for(i=0;i<=5;i++) cout << " dersort[" << i << "] = " << dersort[i] << "-";
	//cout << endl;


	
	
	//================ Extraction de la combinaison ===============

	ext = buf;

	int lnex = ext.length()-1;
	i = 0;

	while(i <= lnex){
		if(ext.at(i) == '-') ext.at(i) = ';';
		i++;
	}
	ext += '\n';
	
	cout << "\nNuméros sortis :" << endl;
    cout << "================" << endl;
    cout << "\n " << buf << endl;
	cout << "\n extract = " << ext << endl << endl;



	//================ Sauvegarde et transfert ===============

	ofstream outloto ("extract.csv");     // sauvegarde du fichier nomFich ("extract.csv") dans le flux in

	if(!outloto)
    {
		cout << "OUVERTURE DU FICHIER IMPOSSIBLE !! " << "extract.csv" << endl;
		
    }

    outloto << ext;           //Transfert de chaine contenue dans le flux d'entrée, vers le flux string

	outloto.close();

	//-------------------------------

	//system("cp extract.csv /home/phil/DEVEL/CPP/LotoTir"); //copie du fichier combinaison dans LotoTir

	cout << "------------- FICHIER extract.cvs SAUVEGARDÉ !! -------------" << endl << endl;
	
	numextrait = true;

	return;

	//getch();
}



                             /*##################################*/



//*************************************************************************************************
//***************************************** OUVRIR ************************************************
//*************************************************************************************************


void Loto::Ouvrir(string nomFich,
				    string nomArch,
				    string nomFichance, 
				    string nomArchance,
				    string nomFichsort,
				    string nomArchsort){


	//cout << endl << endl << "                   CHARGEMENT ET LECTURE DES FICHIERS DE DONNÉES LOTO" 
	//<< endl<< endl<< endl<< endl;



	//------------- 1ER - Ouverture de loto.csv ---------------------------------------

	ifstream in(nomFich);     	 // Lecture du fichier "loto.csv" dans le flux in


	if(!in)
   	 	{
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
		exit(0);
   	 	}

    stringstream out;            //Création d'un flux string en sortie
    out << in.rdbuf();           //Transfert de chaine contenue dans le flux in, vers le flux string
    string content = out.str();  //copie du contenu du flux in dans un objet string exploitable

	in.close();
	Loto::SetContent(content);

	

	//------------- 2EME - Sauvegarde de loto.csv sous loto-archive.csv ----------------

	ofstream out2(nomArch);    

	if(!out2)
    	{
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
    	}

    out2 << m_content;            //Transfert de chaine string vers le flux out----- 
	out2.close();				  //Fermeture du flux out2


	
	//------------- 3EME - Ouverture de chance.csv -----------------------------------------

	ifstream in3(nomFichance);     //Lecture du fichier "chance.csv" dans le flux in

	if(!in3)
   		{
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
		exit(0);
    	}

	 stringstream out3;           //Création d'un flux string en sortie
   	 out3 << in3.rdbuf();         //Transfert de chaine contenue dans le flux in3, vers le flux string
   	 string chance = out3.str();  //copie du contenu du flux in3 dans un objet string exploitable

	in3.close();
	Loto::SetChance(chance);
	
	
	
	//------------- 4EME - Sauvegarde de chance.csv sous chance-archive.csv ----------------

	ofstream out4(nomArchance);    

	if(!out4)
   		{
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
    	}

    out4 << m_chance;       	  //Transfert de chaine string vers le flux out----- 
	out4.close();				  //Fermeture du flux out4

	
	
	//------------- 5EME - Ouverture de sorties.csv ---------------------------------------

	ifstream in5(nomFichsort);     // Lecture du fichier "sorties.csv" dans le flux in

	if(!in5)
    	{
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
		exit(0);
    	}

	stringstream out5;            //Création d'un flux string en sortie
    out5 << in5.rdbuf();          //Transfert de chaine contenue dans le flux in5, vers le flux string
    string sort = out5.str();     //copie du contenu du flux in5 dans un objet string exploitable

	in5.close();
	Loto::SetSort(sort);
	
	

	//------------- 6EME - Sauvegarde de sorties.csv sous chance-archive.csv ---------------

	ofstream out6(nomArchsort);    

	if(!out6)
    	{
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
    	}

    out6 << m_sort;               //Transfert de chaine string vers le flux out-----
	out6.close();				  //Fermeture du flux out6


	//cout << " - Chargement et lecture des fichiers loto.csv, chance.csv et sorties.csv effectués" << endl;

	getch(); general.Effacer();


	//return m_content;
	//return m_chance;
	//return m_sort;
    return;

}
 
                                  
                             /*##################################*/



//*************************************************************************************************
//******************************************  INIT  ***********************************************
//*************************************************************************************************

void Loto::Init(){

	char bufptr[20000];
	char chanptr[2000];
	char sortptr[20000];
	//char tmp[200];            // déclarés dan loto.h
	//char chmp[100];	
	//char srmp[100]; //200
	int i,j;
    int n;
	size_t nb;
	
	strcpy(tmp,"");
	strcpy(bufptr,"");
	strcpy(chmp,"");
	strcpy(chanptr,"");
	strcpy(srmp,"");
	strcpy(sortptr,"");



	//==================================== Traitement de bufptr ===================================


	strcpy(bufptr,m_content.c_str());
	//cout << "bufptr =  " << bufptr << endl;
	//getch();

	i = j = 0;
	n = 0;
	nb = 49;
	lg = 0;
	tir = 0;	
	//num[5000]; //dans loto.h

	cout << endl << "=========== COMPTAGE DES NUMÉROS SORTIS ET DE LEURS SITUATIONS ===========" << endl << endl << endl;

	for(tir = 1; tir <= nb; tir++) {  //nb = 49 à la place de 10
	
		while(bufptr[i] != '\n') {		
			tmp[j] = bufptr[i];		
			j++;

			if(bufptr[i+1] == ';') { 	// si le caractère suivant est un ;			
				tmp[j]='\0';			// écrétage du tampon tmp avant numérisation du contenu
				n++;
				num[n] = atoi(tmp);		// numérisation (int) du contenu du tampon tmp
				j=-1;					// décrémentation à -1 du compteur j après passage du ;
										//cout << "tmp = " << tmp << " -- num[" << n << "] = " << num[n] << endl;
				strcpy(tmp,"");			// effacement du tampon tmp
			}
			if(bufptr[i+1] == '\n') {   // si le caractère suivant est \n fin de tirage analysé;	
				tmp[j]='\0';            // écrétage du tampon tmp avant numérisation du contenu					
				n++;				 
				num[n] = atoi(tmp);		// numérisation (int) du contenu du tampon tmp
				j=0;					// mise à 0 du compteur j après passage du \n (passage au tirage analysé suivant)
										// A conserver -- cout << "tmp = " << tmp << " -- num[" << n << "] = " << num[n] << endl << endl;
				strcpy(tmp,"");			// effacement du tampon tmp	
				lg++;					// nbre de numéros du loto, lg incrémenté à chaque fin de tirage analysé
			}
			i++;
		}
		i++;		
	}

	longnum = n;

	cout << "- 1er test des num[] - Fichier bufptr --ligne 310" << endl << endl;


	for(i=0;i<=n;i++) {
		cout << "num[" << i << "] = " << num[i] << " - ";
		if(i %5 == 0) cout << endl;
	}

	

	cout << endl << endl << "longueur du bufptr = " << strlen(bufptr) << endl;
	cout << "nombre de numéros du loto = " << lg << endl;
	cout << "nombre de valeurs enregistrées dans num[] = " << n << endl;
	cout << "Fin du comptage des numéros sortis et de leurs situations" << endl << endl;

	//getch(); general.Effacer();



	//==================================== Traitement de chanptr ===================================
	
	
	strcpy(chanptr,m_chance.c_str());
	//cout << "chanptr =  " << chanptr << endl;
	//getch();

	i = j = 0;
	n = 0;
	nb = 10;
	//int chnum[2000];  //dans loto.h
	tir = 0;	
	lg = 0;

	
for(tir = 1; tir <= nb; tir++) {
	
		while(chanptr[i] != '\n') {		
			chmp[j] = chanptr[i];		
			j++;

			if(chanptr[i+1] == ';') { 	// si le caractère suivant est un ;			
				chmp[j]='\0';			// écrétage du tampon chmp avant numérisation du contenu
				n++;
				chnum[n] = atoi(chmp);	// numérisation (int) du contenu du tampon chmp
				j=-1;					// décrémentation à -1 du compteur j après passage du ;
										//cout << "chmp = " << chmp << " -- chnum[" << n << "] = " << cnnum[n] << endl;
				strcpy(chmp,"");		// effacement du tampon chmp
			}

			if(chanptr[i+1] == '\n') {  // si le caractère suivant est \n fin de tirage ;	
				chmp[j]='\0';          	// écrétage du tampon chmp avant numérisation du contenu					
				n++;				 
				chnum[n] = atoi(chmp);	// numérisation (int) du contenu du tampon chmp
				j=0;					// mise à 0 du compteur j après passage du \n (passage au tirage suivant)
										// A conserver -- cout << "chmp = " << chmp << " -- chnum[" << n << "] = " << chnum[n] << endl << endl;
				strcpy(chmp,"");		// effacement du tampon chmp	
				lg++;					// nbre de numéros chances, lg incrémenté à chaque fin de tirage analysé				
			}
			i++;
		}
		i++;		
	}


	cout << "- 1er test des chnum[] -- ligne 372" << endl << endl;

	for(i=0;i<=n;i++) {
		cout << "chnum[" << i << "] = " << chnum[i] << " - ";
		if(i %5 == 0) cout << endl;
	}

	cout << endl << "longueur du chanptr = " << strlen(chanptr) << endl;
	cout << "nombre de numéros chance = " << lg << endl;
	cout << "nombre de valeurs enregistrées dans chnum[] = " << n << endl;
	cout << "Fin du comptage des numéros chance et de leurs situations" << endl << endl;

	//getch(); general.Effacer();



	//==================================== Traitement de sortptr ===================================
	
	
	strcpy(sortptr,m_sort.c_str());
	//cout << "sortptr =  \n" << sortptr << endl;
	//getch();

	i = j = 0;
	n = 0;   			//compteur et indice du tampon numérique srtnum             
	nb = 1000; //900		//nomnbre total de sorties à examiner
	//int srtnum[5000]; //tampon numérique contenant la valeur int du tampon alphnumérique srmp[]
	tir = 0;			//compteur des sorties	
	lg = 0;				//compteur combinaisons de numéros sortis

	for(tir = 1; tir <= nb; tir++) {
	
		while(sortptr[i] != '\n') {		
			srmp[j] = sortptr[i];		
			j++;  

			if(sortptr[i+1] == ';') { 	
				srmp[j]='\0';
				n++;		
				srtnum[n] = atoi(srmp);	
				j=-1;	
								
				strcpy(srmp,"");					
			}	

			if(sortptr[i+1] == '\n') {  // si le caractère suivant est \n fin de tirage ;	
				srmp[j]='\0';          	// écrétage du tampon chmp avant numérisation du contenu					
				n++;				 
				srtnum[n] = atoi(srmp);	// numérisation (int) du contenu du tampon chmp
				j=0;					// mise à 0 du compteur j après passage du \n (passage au tirage suivant)
										// A conserver -- cout << "chmp = " << chmp << " -- chnum[" << n << "] = " << chnum[n] << endl << endl;
				strcpy(srmp,"");		// effacement du tampon chmp	
				lg++;					// nbre de combinaisons, lg incrémenté à chaque fin de tirage analysé				
			}
			i++;
		}
		i++;		
	}


	cout << "- 1er test des srtnum[] -- ligne 431" << endl << endl;

	for(i=0;i<=n;i++) { //n //100
		cout << "srtnum[" << i << "] = " << srtnum[i] << " - ";
		if(i %6 == 0) cout << endl;
	}

	cout << endl <<endl;
	cout << "longueur du sortptr = " << strlen(sortptr) << endl;
	cout << "nombre de combinaisons de numéros sortis = " << lg << endl;
	cout << "nombre de valeurs enregistrées dans strnum[] = " << n << endl;	
	cout << "Fin du comptage des numéros sortis et de leurs situations" << endl << endl << endl;

	//getch(); 
	general.Effacer();

	
	/*====================================================
	
	cout << "- 2ème TEST des num[] - Fichier bufptr --ligne 310" << endl << endl;


	for(i=0;i<= longnum;i++) {
		cout << "num[" << i << "] = " << num[i] << " - ";
		if(i %5 == 0) cout << endl;
	}

	cout << endl << endl << "longueur du bufptr = " << strlen(bufptr) << endl;
	cout << "nombre de numéros du loto = " << lg << endl;
	cout << "nombre de valeurs enregistrées dans num[] = " << n << endl;
	cout << "Fin du comptage des numéros sortis et de leurs situations" << endl << endl;

	


	// ===========================
	*/
	
	//getch(); //general.Effacer();


	//=========== Init. des structures de tableaux int num[], int chnum[], int srtnum[] ============


	cout << "=== INIT. STRUCTURES DE TABLEAUX INT NUM[], INT CHNUM[], INT SRTNUM[] ===" << endl << endl << endl;

	j = 1;
	int r = 1; //1
	
	for (n=1;n<=49;n++){		
			j = r;
			tirage[n].numero = num[j];
			j = r+1;
			tirage[n].reussite = num[j];
			j = r+2;
			tirage[n].formactuel = num[j];
			j = r+3;
			tirage[n].ecartmaxi = num[j];
			j = r+4;
			tirage[n].ecartactuel = num[j];
			j = r+5;
			tirage[n].note = num[j];		
			r = j+1;
	}
	

	j = 1;
	r = 1; //1

	for (n=1;n<=10;n++){		
			j = r+0;
			tirchance[n].numero = chnum[j];
			j = r+1;
			tirchance[n].reussite = chnum[j];
			j = r+2;
			tirchance[n].formactuel = chnum[j];
			j = r+3;
			tirchance[n].ecartmaxi = chnum[j];
			j = r+4;
			tirchance[n].ecartactuel = chnum[j];
			j = r+5;
			tirchance[n].note = chnum[j];		
			r = j+1;
	}

	j = 1;
	r = 1; //1

	for (n=1;n<=900;n++){		
			j = r+0;
			tirsort[n].numeroun = srtnum[j];
			j = r+1;
			tirsort[n].numerodeux = srtnum[j];
			j = r+2;
			tirsort[n].numerotrois = srtnum[j];
			j = r+3;
			tirsort[n].numeroquatre = srtnum[j];
			j = r+4;
			tirsort[n].numerocinq = srtnum[j];
			j = r+5;
			tirsort[n].numerochance = srtnum[j];	
			r = j+1;
	}





	//à conserver
	cout << "- 1er test de la structure tirage -- ligne 515" << endl << endl;


	for (n=1;n<=49;n++){	

			cout << " tirage[" << n << "].numero = " <<  tirage[n].numero << endl;
			
			cout << " tirage[" << n << "].reussite = " << tirage[n].reussite << endl;
			
			cout << " tirage[" << n << "].formactuel = " << tirage[n].formactuel << endl;			
			
			cout << " tirage[" << n << "].ecartmaxi = " <<  tirage[n].ecartmaxi  << endl;				
			
			cout << " tirage[" << n << "].ecartactuel = " <<  tirage[n].ecartactuel << endl;	

			cout << " tirage[" << n << "].note = " <<  tirage[n].note << endl << endl;	
			
	}
	

	cout << " MONtirage[" << 5 << "].reussite = " << tirage[5].reussite << endl; 		
	cout << " MONtirage[" << 33 << "].ecartmaxi = " << tirage[33].ecartmaxi << endl;
	cout << " Fin du test de la structure tirage" << endl << endl; 

	//getch();

	cout << endl << endl;



	// à conserver
	cout << "- 1er test de la structure tirchance -- ligne 545" << endl << endl;


	for (n=1;n<=10;n++){		
			
			cout << " tirchance[" << n << "].numero = " <<  tirchance[n].numero << endl;
			
			cout << " tirchance[" << n << "].reussite = " << tirchance[n].reussite << endl;
			
			cout << " tirchance[" << n << "].formactuel = " << tirchance[n].formactuel << endl;	
						
			cout << " tirchance[" << n << "].ecartmaxi = " <<  tirchance[n].ecartmaxi  << endl;
			
			cout << " tirchance[" << n << "].ecartactuel = " <<  tirchance[n].ecartactuel << endl;	

			cout << " tirchance[" << n << "].note = " <<  tirchance[n].note << endl << endl;	
			
	}	


	cout << " MONtirageChance[" << 5 << "].reussite = " << tirchance[5].reussite << endl; 		
	cout << " MONtirageChance[" << 7 << "].reussite = " << tirchance[7].reussite << endl;	
	cout << " Fin du test de la structure tirchance" << endl << endl;

	//getch();

	cout << endl << endl;

	// à conserver
	cout << "- 1er test de la structure tirsort -- ligne 575" << endl << endl;
	

	for (n=1;n<=900;n++){		
			
			cout << " tirsort[" << n << "].numeroun = " <<  tirsort[n].numeroun << endl;

			cout << " tirsort[" << n << "].numerodeux = " <<  tirsort[n].numerodeux << endl;

			cout << " tirsort[" << n << "].numerotrois = " <<  tirsort[n].numerotrois << endl;

			cout << " tirsort[" << n << "].numeroquatre = " <<  tirsort[n].numeroquatre << endl;

			cout << " tirsort[" << n << "].numerocinq = " <<  tirsort[n].numerocinq << endl;

			cout << " tirsort[" << n << "].numerochance = " <<  tirsort[n].numerochance << endl << endl;

	}	
	

	cout << " MONtirageSorties[" << 5 << "].numeroun = " << tirsort[5].numeroun << endl; 		
	cout << " MONtirageSorties[" << 7 << "].numeroquatre = " << tirsort[7].numeroquatre << endl;	
	cout << " Fin du test de la structure tirsort" << endl << endl;


   	//getch(); 
	general.Effacer();


	//==== Retour à main() ====
	
}


//*************************************************************************************************
//****************************************** SAISIE ***********************************************
//*************************************************************************************************

void Loto::Saisie(string nomFich,string nomFichance,string nomFichsort){

	/*
	cout << "- 2ème test du tableau num[] -- ligne 948" << endl << endl;

	for(i=0;i<=(49*5);i++) {
		cout << "num[" << i << "] = " << num[i] << " - ";
		if(i %5 == 0) cout << endl;
	}
	
	//getch();
	general.Effacer();
	
	*/

	Cadre VueSaisie;

	int depx = 7; // Point de départ horizontal du tracé du tablo
	int depy = 2; // Point de départ vertical du tracé du tablo

	VueSaisie.SetLarge(60); // l
	VueSaisie.SetHaut(5);   // h
	VueSaisie.SetTitre(" AFFICHAGE DU DERNIER TIRAGE "); // titre

	int sizetitre = VueSaisie.GetTitre().size();
	int xtitre = (VueSaisie.GetLarge() - sizetitre)/1.3;//2

	//system("clear");
	VueSaisie.Effacer();

	VueSaisie.Gotoxy(xtitre,depy-1);
	cout << VueSaisie.GetTitre();
	
	VueSaisie.Tablo(depx,depy,VueSaisie.GetLarge(),VueSaisie.GetHaut());


	string actuel = ";";	
	int numsorti[6];
	//int c = 0;
	string tmp; //string temporaire
	string pds;
	string zero = "0";
	//size_t sz;
	

	//================================= Saisie du dernier tirage  ================================


	VueSaisie.Gotoxy(10,5);		
	cout << "    Combinaison des numéros sortis   " << buf << endl;
	
	
	//----------------
	
	numsorti[0] = atoi(dersort[0].c_str());
	if(numsorti[0] <= 49){		
		actuel += dersort[0];
		actuel.append(";");
	}
	
	//----------------
	
	numsorti[1] = atoi(dersort[1].c_str());
	if(numsorti[1] <= 49){		
		actuel += dersort[1];
		actuel.append(";");
	}
	
//----------------
	
	numsorti[2] = atoi(dersort[2].c_str());
	if(numsorti[2] <= 49){		
		actuel += dersort[2];
		actuel.append(";");
	}
	
	//----------------
	
	numsorti[3] = atoi(dersort[3].c_str());
	if(numsorti[3] <= 49){		
		actuel += dersort[3];
		actuel.append(";");
	}
	
	//----------------
	
	numsorti[4] = atoi(dersort[4].c_str());
	if(numsorti[4] <= 49){		
		actuel += dersort[4];
		actuel.append(";");
	}

	//----------------Numéro chance--------------
	
	numsorti[5] = atoi(dersort[5].c_str());
	if(numsorti[5] <= 10){		
		actuel += dersort[5];
		actuel.append(";");
	}

	VueSaisie.Gotoxy(22,10);
	cout <<  numsorti[0] << " -- " << numsorti[1] << " -- " << numsorti[2] << " -- " << numsorti[3] << " -- " << numsorti[4] << " -- " << numsorti[5] << endl;

	cout << endl << endl << endl << endl;
		
	m_sorties = actuel;
	
getch();
	//============= Ajout et sauvegarde du dernier tirage à la base des numéros sortis ================ 

	//m_sorties = ext;

	// suppression du premier ';'
	
	string newsorties = m_sorties.substr(1);

	// suppression du dernier ';'
	if(!newsorties.empty())
		newsorties.pop_back();

	// ajout retour ligne
	newsorties += '\n';

	// ajout du reste des combinaisons
	newsorties += m_sort;

	

	//------- Sauvegarde de sorties-test.csv -----------

	ofstream out7("sorties_test.csv");    

	if(!out7)
    {
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
    }

    out7 << m_sort;          //Transfert de chaine contenue dans le flux d'entrée, vers le flux string
	out7.close();

 	cout << "\n\n SAUVEGARDE EFFECTUEE sous sorties_test.csv" << endl;
	
	
	
	// ------ Sauvegarde de sorties.csv ----------------

	fstream out8("sorties.csv");    

	if(!out8)
    {
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
    }

    out8 << newsorties;          //Transfert de chaine contenue dans le flux d'entrée, vers le flux string
	out8.close();

 	cout << "\n\n SAUVEGARDE EFFECTUEE sous sorties.csv" << endl;

	
	//getch(); 
	general.Effacer();

	

	//================= Retraitement actualisé après saisie du dernier tirage ====================

	
	// 1 - Traitement de sortptr -------------------------------------------------

	cout << "- Rechargement du fichier sorties.csv après ajout du dernier tirage -- ligne 938 -----" << endl << endl;

	ifstream in5("sorties.csv");     // Lecture du fichier "sorties.csv" dans le flux in

	if(!in5)
    {
		//cout << "OUVERTURE DU FICHIER IMPOSSIBLE !! " << nomFichsort << endl;
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
		exit(0);
    }

	stringstream out5;            //Création d'un flux string en sortie
    out5 << in5.rdbuf();          //Transfert de chaine contenue dans le flux d'entrée, vers le flux string
    string sort = out5.str();     //copie du contenu du flux string dans un objet string exploitable
	
	in5.close();
	Loto::SetSort(sort);	

	strcpy(sortptr,m_sort.c_str()); //Recopie de string m_sort dans tableau sortptr (taille = 20000)



	// TEST ERREUR =============================================================================

	cout << "sortptr =  \n" << sortptr << endl << endl;
	cout << "sortptr =  \n" << m_sort.c_str() << endl << endl;
	cout << "m_sort =  \n" << m_sort << endl;

	//getch();
	general.Effacer();
	//========================================================================================

	
	cout << "- Traitement du fichier sorties.csv après ajout du dernier tirage -- ligne 964 -----" << endl << endl;

	i = j = 0;
	n = 0;   			//compteur et indice du tampon numérique srtnum             
	nb = 900; //900		//nomnbre total de sorties à examiner
	//int srtnum[5000]; //tampon numérique contenant la valeur int du tampon alphnumérique srmp[]
	tir = 0;			//compteur des sorties	
	lg = 0;				//compteur combinaisons de numéros sortis

	for(tir = 1; tir <= nb; tir++) {
	
		while(sortptr[i] != '\n') {		
			srmp[j] = sortptr[i];		
			j++;  

			if(sortptr[i+1] == ';') { 	
				srmp[j]='\0';
				n++;		
				srtnum[n] = atoi(srmp);	
				j=-1;	
								
				strcpy(srmp,"");					
			}	

			if(sortptr[i+1] == '\n') {  // si le caractère suivant est \n fin de tirage ;	
				srmp[j]='\0';          	// écrétage du tampon chmp avant numérisation du contenu					
				n++;				 
				srtnum[n] = atoi(srmp);	// numérisation (int) du contenu du tampon chmp
				j=0;					// mise à 0 du compteur j après passage du \n (passage au tirage suivant)
										// A conserver -- cout << "chmp = " << chmp << " -- chnum[" << n << "] = " << chnum[n] << endl << endl;
				strcpy(srmp,"");		// effacement du tampon chmp	
				lg++;					// nbre de combinaisons, lg incrémenté à chaque fin de tirage analysé				
			}
			i++;
		}
		i++;		
	}

	cout << "Longueur du sortptr = " << strlen(sortptr) << endl;
	cout << "nombre de numéros sortis = " << lg << endl;
	cout << "Fin du comptage des numéros sortis et de leurs situations" << endl << endl << endl;



	cout << "- 3ème test des srtnum[] -- ligne 1008" << endl << endl;
	for(i=1;i<=50;i++) cout << "srtnum[" << i << "] = " << srtnum[i] << endl;

	cout << endl << endl << endl;

	//getch();
	general.Effacer();


	
	// 2 - Traitement de bufptr ---------------------------------------------------------

	cout << "- 3ème test des num[] -- ligne 1006" << endl << endl;
	for(i=0;i<=50;i++) cout << "num[" << i << "] = " << num[i] << " - ";

	cout << endl << endl << endl;

	//getch();

	

	// 3 - Mise à jour et test de la structure tirsort après saisie du dernier tirage -----
	
	cout << "- Mise à jour et test de la structure tirsort après saisie du dernier tirage -- ligne 1031" << endl << endl;

	j = 1;
	int r = 0; //1

	for (n=1;n<=1000;n++){		
			j = r+1;
			tirsort[n].numeroun = srtnum[j];
			cout << "tirsort[" << n << "].numeroun = " << tirsort[n].numeroun << endl;
			j = r+2;
			tirsort[n].numerodeux = srtnum[j];
			cout << "tirsort[" << n << "].numerodeux = " << tirsort[n].numerodeux << endl;
			j = r+3;
			tirsort[n].numerotrois = srtnum[j];
			cout << "tirsort[" << n << "].numerotrois = " << tirsort[n].numerotrois << endl;
			j = r+4;
			tirsort[n].numeroquatre = srtnum[j];
			cout << "tirsort[" << n << "].numeroquatre = " << tirsort[n].numeroquatre << endl;
			j = r+5;
			tirsort[n].numerocinq = srtnum[j];
			cout << "tirsort[" << n << "].numeroucinq = " << tirsort[n].numerocinq << endl;
			j = r+6;
			tirsort[n].numerochance = srtnum[j];	
			cout << "tirsort[" << n << "].numerochance = " << tirsort[n].numerochance << endl;
			r = j;
	}

	cout << endl << endl << endl;

	//getch();
	general.Effacer();

	

	// 4 - Test de la structure tirage après saisie du dernier tirage --------------------
	
	
	cout << "- Test de la structure tirage après saisie du dernier tirage -- ligne 1052" << endl << endl;


	//___ test structure à conserver	
	for (int n=1;n<=49;n++){		
			
			cout << " tirage[" << n << "].numero = " <<  tirage[n].numero << endl;
			
			cout << " tirage[" << n << "].reussite = " << tirage[n].reussite << endl;
			
			cout << " tirage[" << n << "].formactuel = " << tirage[n].formactuel << endl;			
			
			cout << " tirage[" << n << "].ecartmaxi = " <<  tirage[n].ecartmaxi  << endl;
			
			cout << " tirage[" << n << "].ecartactuel = " <<  tirage[n].ecartactuel << endl;	

			cout << " tirage[" << n << "].note = " <<  tirage[n].note << endl;	
			
			cout << endl;
			
	}	

	cout << "\n- Fin du test de la structure tirage" << endl << endl << endl;

	//getch();general.Effacer();


	cout << "- Test de la structure tirsortaprès saisie du dernier tirage -- ligne 1080" << endl << endl;

	for(i=0;i<=20;i++) cout << "srtnum[" << i << "] = " << srtnum[i] << endl;

	cout << endl << endl << endl;

	//___ test structure à conserver	
	for (int n=1;n<=900;n++){		
			
			cout << " tirsort[" << n << "].numeroun = " <<  tirsort[n].numeroun << endl;
			
			cout << " trisort[" << n << "].numerodeux = " << tirsort[n].numerodeux << endl;
			
			cout << " tirsort[" << n << "].numerotrois = " << tirsort[n].numerotrois << endl;		
			
			cout << " tirsort[" << n << "].numeroquatre = " <<  tirsort[n].numeroquatre << endl;
			
			cout << " tirsort[" << n << "].numerocinq = " <<  tirsort[n].numerocinq << endl;	

			cout << " tirsort[" << n << "].numerochance = " <<  tirsort[n].numerochance << endl;
			
			cout << endl;
			
	}
	

	cout << "\n- Fin du test de saisie des numéros dans la structure tirsort" << endl << endl << endl;

	//getch();
	general.Effacer();

	
	//return m_sorties;

}


                             /*##################################*/



//*************************************************************************************************
//***************************************** SETNUMSORTI *******************************************
//*************************************************************************************************

int Loto::SetNumsorti(){

	// Conversion de la string m_sorti en tableau string m_element puis en tablea in m_numsorti

	string search_str = std::string(";");

	int derpos = m_sorties.size()-1;
    cout << "- Position du dernier caractère de la string m_sorties : " << derpos << endl;

	int pos = 0;
	int pas = 0;
	int nb = 0;

	while (pos < derpos) {				  // Calcul de la taille du futur tableau d'éléments'
   		pos = m_sorties.find (";",pos);
		//pas = m_sorties.find (";",pos+1);
		nb++;
		pos++;
	}

	cout << "pos = " << pos << endl;


	m_element = new string[nb]; 		  // Définition du tableau d'éléments'

	pos =0;
	pas = 0;
	nb = 0;
	int longelem = 0;

	while (pos < derpos) {  			  // Remplissage de m_elment à partir de content
   		pos = m_sorties.find (";",pos);   //pos
		//cout << "pos = " << pos << endl;
		pas = m_sorties.find (";",pos+1); //pos+1 
   		//cout << "pas = " << pas << endl;
		longelem = (pas-pos)-1;		
		m_element[nb] = m_sorties.substr(pos+1, longelem); // pos+1
		nb++;
		pos++;
	}
	
	cout << "m_elements =  " 
	         << m_element[0]
             << " - " << m_element[1]
             << " - " << m_element[2]
             << " - " << m_element[3]
			 << " - " << m_element[4]
			 << " - " << m_element[5]
             << endl; //Controle du tableau
	
	
	for(int i=0;i<=5;i++){
		m_numsorti[i] = atoi(m_element[i].c_str());  // conversion m_element[] en int numsorti[]		
		cout << endl << "               m_numsorti[" << i << "] = " << m_numsorti[i];	
	}
	cout << endl << endl;

	//getch();
	//general.Effacer();

	return *m_numsorti;
}

                                 
                             /*##################################*/



//*************************************************************************************************
//***************************************** TESTNUMSORTI ******************************************
//*************************************************************************************************

void Loto::TestNumsorti(){

	cout << "- Test de la valeur du tableau m_numsorti" << endl << endl;

	cout << "m_content = " << endl << m_content << endl;

	for(int i=0;i<=5;i++){
		cout << endl << "m_numsorti[" << i << "] = " << m_numsorti[i] << endl;	
	}
	
	//getch();
	general.Effacer();
}


                                 
                             /*##################################*/



//*************************************************************************************************
//******************************************* MISAJOUR ********************************************
//*************************************************************************************************

void Loto::Misajour(){

	int t,n;
	//int nb = 6;
	int nt = 49;

	// 1 - Test de la structure tirage après saisie du dernier tirage ----------------------------

	cout << "- Test de la structure tirage" << endl << endl;

	for (n=1;n<=nt;n++){		
			
			cout << " tirage[" << n << "].numero = " <<  tirage[n].numero << endl;
			
			cout << " tirage[" << n << "].reussite = " << tirage[n].reussite << endl;
			
			cout << " tirage[" << n << "].formactuel = " << tirage[n].formactuel << endl;			
			
			cout << " tirage[" << n << "].ecartmaxi = " <<  tirage[n].ecartmaxi  << endl;
			
			cout << " tirage[" << n << "].ecartactuel = " <<  tirage[n].ecartactuel << endl;	

			cout << " tirage[" << n << "].note = " <<  tirage[n].note << endl;	
			
	}
	
	//getch();
	


    // 2 -  Extraction de numéros sortis (hors n°chance) lors des 10 derniers tirages ------------

	cout << "- Extraction de numéros sortis (hors n°chance) lors des 10 derniers tirages" << endl << endl;

    n = 0;
    int j = 1;
    int numchoidix[61];
    
    for (n=1;n<=60;n+=5){		//1		
		numchoidix[n] = tirsort[j].numeroun; 
		numchoidix[n+1] = tirsort[j].numerodeux; 
		numchoidix[n+2] = tirsort[j].numerotrois; 
		numchoidix[n+3] = tirsort[j].numeroquatre;
		numchoidix[n+4] = tirsort[j].numerocinq; 
		j++;
	}

	
	
	//getch();



	// 3 -  Listing des 50 premiers n° extraits parmi les sortis ---------------------------------
	
	cout << "- Listing des 50 premiers n° extraits parmi les sortis" << endl << endl;
			
	for (n=1;n<=51;n++){				
		cout << numchoidix[n] << " - ";			
	}

	cout << endl << endl;
		
	//getch();
	general.Effacer();


 	// 4 -  Extraction de numéros chance sortis lors des 10 derniers tirages ------------

	cout << "- Extraction de numéros chance sortis lors des 10 derniers tirages" << endl << endl;

    n = 0;
    j = 1;
    int numchancedix[11];

    while (n <= 10 ){		//1
        numchancedix[n] = tirsort[j].numerochance;
        cout << "numchancedix[" << n << "] = " << numchancedix[n] << endl;
        j++;
        n++;
    }

	
	//getch();
	general.Effacer();//&&&&&&&&&&&&&&&&&&&&&&&&&&&&


	// 3( -  Listing des 10 premiers n° extraits parmi les n° chance sortis ---------------
	
	cout << "- Listing des 10 premiers n° extraits parmi les n° chance sortis -- ligne 1323" << endl << endl;
			
	for (n=1;n<=10;n++){				
		cout << numchancedix[n] << " - ";			
	}

	cout << endl << endl;
		
	//getch();
	general.Effacer();//&&&&&&&&&&&&&&&&&&&&&&&&&&&&

	
	
//================================= ACTUALISATION DE LA STRUCTURE TIRAGE  ================================


	// 1 - Recherche de nombre de fois que sont sortis chaque numéro lors des 10 derniers tirage --
    //     Ce nombre de fois indique LA FORME ACTUELLE DU NUMÉRO.
	//     Mise à jour de la valeur forme actuelle dans la structure tirage

	cout << endl << endl;	

	cout << "- Recherche du nombre de fois de sortie d'un n° lors des 10 derniers tirages - ligne 1377" << endl << endl;
	
	int form[49];
	i = 0;

	// Remise à 0 de la valeur de forme actuelle avant actualisation
	for(i=1;i<=49;i++) form[i] = 0;
	for(i=1;i<=49;i++) tirage[i].formactuel = 0;

	// Mise à jour de la valeur de forme actuelle
	for (i=1;i<=49;i++){
		for(n=1;n<=50;n++){
			if(i == numchoidix[n]) {
				tirage[i].formactuel++;
				form[i]++;
			}			
		}
	}

	cout << endl;

	for(i=1;i<=49;i++) {

		cout << "- Forme actuelle du n° " << i << " = " << tirage[i].formactuel << endl;	

	}

	cout << endl << endl;

	//getch();
	general.Effacer();//&&&&&&&&&&&&&&&&&&&&&&&&&&&&



    // 2 - Mise à jour des valeurs RÉUSSITE, ÉCARTACTUEL ET ÉCARTMAXI de l'ensemble des numéros ----

	///////// ECART ACTUEL ///////

	//------ Incrément de 1 de l'ècart actuel de tous les numéros

	for(t=1;t<=49;t++){ 
		tirage[t].numero = t;
		tirage[t].ecartactuel++;	
	}

	//------ Mise à 0 de l'écart actuel des numéros sortis

	for(t=1;t<=49;t++){ 
		tirage[t].numero = t;
		for(i=0;i<=4;i++) {
			if(tirage[t].numero == m_numsorti[i]){  
				tirage[t].ecartactuel = 0;	
				cout << "tirage[" << t << "].ecartactuel = " << tirage[t].ecartactuel  << " --- m_numsorti = " << m_numsorti[i] << endl;
				break;
			}
		}		
	}

	///////// ECART MAXI ///////

	//------ Incrément de 1 de l'écart maxi de tous les numéros

	for(t=1;t<=49;t++){ 
		tirage[t].numero = t;
		tirage[t].ecartmaxi++;	
	}

	//------ Maintien de la réussite des numéros sortis

	for(t=1;t<=49;t++){ 
		tirage[t].numero = t;
		for(i=0;i<=4;i++) {
			if(tirage[t].numero == m_numsorti[i]){  
				tirage[t].ecartmaxi--;	
				cout << "tirage[" << t << "].ecartmaxi = " << tirage[t].ecartmaxi  << " --- m_numsorti = " << m_numsorti[i] << endl;
				break;
			}
		}		
	}

	///////// REUSSITE ////////

	//------ Incrément de 1 de la réussite des numéros sortis

	for(t=1;t<=49;t++){ 
		tirage[t].numero = t;
		for(i=0;i<=4;i++) {
			if(tirage[t].numero == m_numsorti[i]){  
				tirage[t].reussite++;	
				cout << "tirage[" << t << "].reussite = " << tirage[t].reussite  << " --- m_numsorti = " << m_numsorti[i] << endl;
				break;
			}
		}		
	}
	
	//getch();


	// 3 - Boucle de remise à 0 des NOTES avant Calcul de probabilité	
	
	for(t=1;t<=49;t++){  
			tirage[t].note = 0;		
	}

	
	/* 4 - Test de la structure tirage après saisie du dernier tirage ----------------------------

	cout << "\nControle du contenu de la structure tirage après mise à jour -- ligne 1733 =====" << endl << endl;

	for(t=1;t<=49;t++){  						// controle du contenu de la structure
		cout 	<< tirage[t].numero << " - " 
				<< tirage[t].reussite << " - " 
				<< tirage[t].formactuel << " - " 
				<< tirage[t].ecartmaxi  << " - " 
				<< tirage[t].ecartactuel << " - " 
				<< tirage[t].note << endl;
	 }
	
	//getch();
	*/

	general.Effacer();//&&&&&&&&&&&&&&&&&&&&&&&&&&&&



//================================= ACTUALISATION DE LA STRUCTURE CHANCE  ================================

	
	// 1 - Recherche de nombre de fois que sont sortis les N° chance lors des 10 derniers tirage --
    //     Ce nombre de fois indique LA FORME ACTUELLE DU NUMÉRO.
	//     Mise à jour de la valeur forme actuelle dans la structure chance

	cout << endl << endl;	

	cout << "- Recherche du nombre de sortie d'un n° chance lors des 10 derniers tirages - ligne 1468" << endl << endl;
	
	int formchance[11];
	i = 0;

	// Remise à 0 de la valeur de forme actuelle avant actualisation
	for(i=1;i<=11;i++) formchance[i] = 0;
	for(i=1;i<=11;i++) tirchance[i].formactuel = 0;

	// Mise à jour de la valeur de forme actuelle
	for (i=1;i<=10;i++){
		for(n=1;n<=10;n++){
			if(i == numchancedix[n]) {
				tirchance[i].formactuel++;
				formchance[i]++;
			}			
		}
	}

	cout << endl;

	for(i=1;i<=10;i++) {

		cout << "- Forme actuelle du n° chance " << i << " = " << tirchance[i].formactuel << endl;	

	}

	cout << endl << endl;

	//getch();
	general.Effacer();



	// 2 - Mise à jour des valeurs RÉUSSITE, ÉCARTACTUEL ET ÉCARTMAXI des numéros chance----

	///////// ECART ACTUEL ///////

	//------ Incrément de 1 de l'ècart actuel de tous les numéros

	for(t=1;t<=10;t++){ 
		tirchance[t].numero = t;
		tirchance[t].ecartactuel++;	
	}

	//------ Mise à 0 de l'écart actuel des numéros sortis

	for(t=1;t<=10;t++){ 
		tirchance[t].numero = t;
		if(tirchance[t].numero == m_numsorti[5]){    // m_numsorti[5] est le numéro chance sorti
			tirchance[t].ecartactuel = 0;	
			cout << "tirchance[" << t << "].ecartactuel = " << tirchance[t].ecartactuel  << " --- m_numsorti = " << m_numsorti[i] << endl;
			break;
		}		
	}

	///////// ECART MAXI ///////

	//------ Incrément de 1 de l'écart maxi de tous les numéros chance

	for(t=1;t<=10;t++){ 
		tirchance[t].numero = t;
		tirchance[t].ecartmaxi++;	
	}

	//------ Maintien de la réussite des numéros chance sortis

	for(t=1;t<=10;t++){ 
		tirchance[t].numero = t;
		if(tirchance[t].numero == m_numsorti[5]){  
			tirchance[t].ecartmaxi--;	
			cout << "tirchance[" << t << "].ecartmaxi = " << tirchance[t].ecartmaxi  << " --- m_numsorti = " << m_numsorti[i] << endl;
			break;
		}	
	}

	///////// REUSSITE ////////

	//------ Incrément de 1 de la réussite des numéros sortis

	for(t=1;t<=49;t++){ 
		tirchance[t].numero = t;
		if(tirchance[t].numero == m_numsorti[5]){  
			tirchance[t].reussite++;	
			cout << "tirchance[" << t << "].reussite = " << tirchance[t].reussite  << " --- m_numsorti = " << m_numsorti[i] << endl;
			break;
		}	
	}
	
	//getch();



	// 3 - Boucle de remise à 0 des NOTES de tirchance avant Calcul de probabilité	
	
	for(t=1;t<=10;t++){  
			tirchance[t].note = 0;		
	}

	
	// 4 - Test de la structure tirchance après saisie du dernier tirage ----------------------------

	cout << "\nControle du contenu de la structure tirchance après mise à jour - ligne 1533 =====" << endl << endl;

	for(t=1;t<=10;t++){  						// controle du contenu de la structure
		cout 	<< tirchance[t].numero << " - " 
				<< tirchance[t].reussite << " - " 
				<< tirchance[t].formactuel << " - " 
				<< tirchance[t].ecartmaxi  << " - " 
				<< tirchance[t].ecartactuel << " - " 
				<< tirchance[t].note << endl;
	 }
	
	//getch();


	//????======================= 1ère copie de la structure tirage dans m_content ==============


	cout << "\n\ncopie de la structure tirage dans m_content-- ligne 1964" << endl << endl;
	
	Loto::SetContent("");	// remise à 0 de m_content
	cout     << "\nm_content:"       << m_content << endl;

	string actuel = "";

	for ( int n=1;n<=49;n++){	
			
			tirage[n].numero = n;	
			
			actuel += to_string(tirage[n].numero)  ;				
			actuel.append(";");
			actuel += to_string(tirage[n].reussite) ;
			actuel.append(";");
			actuel += to_string(tirage[n].formactuel);
			actuel.append(";");
			actuel += to_string(tirage[n].ecartmaxi);
			actuel.append(";");
			actuel += to_string(tirage[n].ecartactuel);
			actuel.append(";");
			actuel += to_string(0);
			actuel += "\n";
			
	}

	//cout     << "actuel: \n"       << actuel << endl;

	//getch();

	Loto::SetContent(actuel);

	cout     << "m_content:"       << m_content << endl;
	//getch();

	//======================= 1ère copie de la structure tirchance dans m_chance ==============

	Loto::SetChance("");	
	cout     << "m_chance:"       << m_chance << endl;

	actuel = "";

	for (int n=1;n<=10;n++){

			tirchance[n].numero = n;			
			
			actuel += to_string(tirchance[n].numero)  ;				
			actuel.append(";");
			actuel += to_string(tirchance[n].reussite) ;
			actuel.append(";");
			actuel += to_string(tirchance[n].formactuel);
			actuel.append(";");
			actuel += to_string(tirchance[n].ecartmaxi);
			actuel.append(";");
			actuel += to_string(tirchance[n].ecartactuel);
			actuel.append(";");
			actuel += to_string(0);
			actuel += "\n";
			
	}

	cout     << "actuel:"       << actuel << endl;


	Loto::SetChance(actuel);

	cout     << "m_chance:"       << m_chance << endl;

	//getch();
	general.Effacer();//&&&&&&&&&&&&&&&&&&&&&&&&&&

}

                  
                  
              
                             /*##################################*/



//*************************************************************************************************
//****************************************** CALCUL ***********************************************
//*************************************************************************************************



void Loto::Calcule() {

    Cadre VueCalcul;

	//=================================== Tracé du cadre initial  =================================


	int depx = 2; // Point de départ horizontal du tracé du tablo
	int depy = 1; // Point de départ vertical du tracé du tablo

	VueCalcul.SetLarge(70); // l
	VueCalcul.SetHaut(20);   // h
	VueCalcul.SetTitre(" CALCUL DES SORTIES PROBABLES "); // titre

	int sizetitre = VueCalcul.GetTitre().size();
	int xtitre = ((VueCalcul.GetLarge() - sizetitre)/2) + 3;

	//system("clear");
	VueCalcul.Effacer();

	VueCalcul.Gotoxy(xtitre,depy-1);
	cout << VueCalcul.GetTitre();
	VueCalcul.Tablo(depx,depy,VueCalcul.GetLarge(),VueCalcul.GetHaut()); // Affichage cadre pour calculs
	
	

	//===================== Attribution des points f/ réussite, forme, écarts  TIRAGE =================


	// 1 - Notation de la RÉUSSITE, pour les N° numéros tirage -------------------------------------

	int tireustot = 0;
	for(i=1;i<=49;i++){
		tireustot = tireustot + tirage[i].reussite;
	}
	int tireusmoy = tireustot/49;  //Calcul de la réussite moyenne

	cout << "\n\nReussite totale = " << tireustot << endl; 
	cout << "\n\nReussite moyenne = " << tireusmoy << endl; 

	//getch();
	VueCalcul.Effacer();

	float pts = 0;		// Valeur provisoire du paramètre du tirage = (tirag[].xxxx)

	
	// ---------------- Calcul notation f/fréussite

	
	for(int t=1;t<=49;t++){	

		pts = tirage[t].reussite - tireusmoy;
		cout << "pts = " << pts << endl;	

		// pts = écart entre la réussite et la moyenne des réussites
		// Si pts > 0 augmenter note de racine cubique de pts
		if(pts > 0) tirage[t].note += (abs(cbrt(pts))); // /5
		
		// Si pts < 0 augmenter note de racine carrée de pts
		else if(pts < 0){
			 pts = abs(pts);
			 tirage[t].note += (abs(sqrt(pts))); // /10
		}

		// Si pts == 0 laisser note à 0
		else if(pts == 0){
			 pts = abs(pts);
			 //tirage[t].note += abs(sqrt(1));
			 tirage[t].note += 0;
		}

		cout << "tirage[" << t << "].note = " << tirage[t].note << endl;
		
	}
	
    //getch();
	general.Effacer();

	
	// ---------------- Calcul notation f/forme actuelle

	
	for(int t=1;t<=49;t++){	
		
	// Augmenter note valeur de formactuel
		pts = abs(pts);
		//tirage[t].note += (tirage[t].formactuel / 5);
		tirage[t].note += abs(sqrt(tirage[t].formactuel));  // /15
		cout << "tirage[" << t << "].note = " << tirage[t].note << endl;

	}

	//getch();
	general.Effacer();


	// ---------------- Calcul notation f/ecart maxi

	
	for(int t=1;t<=49;t++){  						// controle du contenu de la structure
		cout << tirage[t].ecartmaxi  << endl;
	 }

	//getch();general.Effacer();

	for(int t=1;t<=49;t++){	
		
	// Augmenter note valeur de pts/49
		pts = abs(tirage[t].ecartmaxi);
		tirage[t].note += abs(sqrt(pts/49)*1.5);

		cout << "tirage[" << t << "].note = " << tirage[t].note << endl;

	}

	//getch();
	general.Effacer();


	// ---------------- Calcul notation f/ecart actuel

	
	for(int t=1;t<=49;t++){  						// controle du contenu de la structure
		cout << tirage[t].ecartactuel  << endl;
	 }

	//getch();
	general.Effacer();

	for(int t=1;t<=49;t++){	
		
	// Diminuer note de la valeur de la racine cubique de pts 
		if(tirage[t].ecartactuel == 0){
			pts = abs(tirage[t].ecartmaxi);
			tirage[t].note -= (cbrt(pts)); // cbrt  
			break; 
		}

		else {
			pts = abs(tirage[t].ecartactuel);
			tirage[t].note -= (cbrt(pts)); // cbrt/9   
			break; 
		}

		cout << "tirage[" << t << "].note = " << tirage[t].note << endl;

	}

	//getch();
	general.Effacer();




	//===================== Attribution des points f/ réussite, forme, écarts  CHANCE ================


	// 1 - Notation de la RÉUSSITE, pour les N° numéros tirage -------------------------------------

	int tireustotch = 0;
	int tireusmoych = 0;

	for(i=1;i<=10;i++){
		tireustotch = tireustotch + tirchance[i].reussite;
	}
	tireusmoych = tireustotch/10;  //Calcul de la réussite moyenne

	cout << "\n\nReussite chance totale = " << tireustotch << endl; 
	cout << "\n\nReussite chance moyenne = " << tireusmoych << endl; 

    // getch();
	VueCalcul.Effacer();


	pts = 0;		// Valeur provisoire du paramètre du tirage = (tirag[].xxxx)

	

	// ---------------- Calcul notation f/fréussite chance

	
	for(int t=1;t<=10;t++){	

		pts = tirchance[t].reussite - tireusmoych;
		cout << "pts = " << pts << endl;	

		// pts = écart entre la réussite et la moyenne des réussites
		
		// Si pts > 0 augmenter note de racine cubique de pts
		if(pts > 0) tirchance[t].note += (abs(cbrt(pts)));
		
		// Si pts < 0 augmenter note de racine carrée de pts
		else if(pts < 0){
			 pts = abs(pts);
			 tirchance[t].note += (abs(sqrt(pts)));
		}

		// Si pts == 0 augmenter note de racine carrée de 1
		else if(pts == 0){
			 pts = abs(pts);
			 tirchance[t].note += 0;
		}

		cout << "tirchance[" << t << "].note = " << tirchance[t].note << endl;
		
	}
	
    //getch();
	general.Effacer();

	
	// ---------------- Calcul notation f/forme actuelle chance

	
	for(int t=1;t<=10;t++){	
		
	// Augmenter note valeur de formactuel
		pts = abs(pts);
		tirchance[t].note += abs(sqrt(tirchance[t].formactuel));  // /5

		cout << "tirchance[" << t << "].note = " << tirchance[t].note << endl;

	}

	//getch();
	general.Effacer();


	// ---------------- Calcul notation f/ecart maxi chance

	
	for(int t=1;t<=10;t++){  						// controle du contenu de la structure
		cout << tirchance[t].ecartmaxi  << endl;
	 }

	//getch();
	general.Effacer();

	for(int t=1;t<=10;t++){	
		
	// Augmenter note valeur de pts/10
		pts = abs(tirchance[t].ecartmaxi);
		tirchance[t].note += abs(sqrt(pts/10)*1.5);

		cout << "tirchance[" << t << "].note = " << tirchance[t].note << endl;

	}

	//getch();
	general.Effacer();


	// ---------------- Calcul notation f/ecart actuel chance

	
	for(int t=1;t<=10;t++){  						// controle du contenu de la structure
		cout << tirchance[t].ecartactuel  << endl;
	 }

	//getch();
	general.Effacer();


	// Diminuer note de la valeur de la racine cubique de pts 
	for(int t=1;t<=10;t++){	

		if(tirchance[t].ecartactuel == 0){
			pts = abs(tirchance[t].ecartmaxi);
			tirchance[t].note -= (cbrt(pts)); // cbrt   
			break;
		}

		else {
			pts = abs(tirchance[t].ecartactuel);
			tirchance[t].note -= (cbrt(pts)); // cbrt/10  
			break;  
		}

		cout << "tirchance[" << t << "].note = " << tirchance[t].note << endl;

	}

	//getch();
	general.Effacer();


	/* // Méthodes de Calculs primaires (1995) 

	for(int t=0;t<=49;t++){	

		pts = tirage[t].reussite / 250;
		tirage[t].note += pts;
		pts = tirage[t].formactuel + 1.2;
		tirage[t].note += pts;	
		pts = tirage[t].ecartmaxi / 50;
		tirage[t].note += pts;	
		pts = tirage[t].ecartactuel / 15.5;
		tirage[t].note += pts;	
		pts = 0;	
	} 

	for(int t=0;t<=10;t++){	

		pts = tirchance[t].reussite / 250;
		tirchance[t].note += pts;
		pts = tirchance[t].formactuel + 1.2;
		tirchance[t].note += pts;	
		pts = tirchance[t].ecartmaxi / 50;
		tirchance[t].note += pts;	
		pts = tirchance[t].ecartactuel / 15.5;
		tirchance[t].note += pts;	
		pts = 0;	
	} 

	for(int t=0;t<=49;t++){	

		pts = tirage[t].reussite / 110;
		tirage[t].note += pts;
		pts = tirage[t].formactuel*1.5;
		tirage[t].note += pts;	
		pts = tirage[t].ecartmaxi /50.6;
		tirage[t].note += pts;	
		pts = tirage[t].ecartactuel / 12.4;
		tirage[t].note += pts;	
		pts = 0;	

	} 

   for(int t=0;t<=49;t++){	

		pts = tirage[t].reussite/2;
		tirage[t].note += pts;
		pts = tirage[t].formactuel/4;
		tirage[t].note += pts;	
		pts = tirage[t].ecartmaxi;
		tirage[t].note += pts;	
		pts = tirage[t].ecartactuel/3;
		tirage[t].note += pts;	
		pts = 0;	
	}
*/

		
	depx = 2; // Point de départ horizontal du tracé du tablo
	depy = 1; // Point de départ vertical du tracé du tablo

	VueCalcul.SetLarge(72); // l
	VueCalcul.SetHaut(20);   // h
	VueCalcul.SetTitre(" CALCUL DES SORTIES TIRAGE PROBABLES "); // titre

	sizetitre = VueCalcul.GetTitre().size();
	xtitre = ((VueCalcul.GetLarge() - sizetitre)/2) + 3;

	//system("clear");
	VueCalcul.Effacer();

	VueCalcul.Gotoxy(xtitre,depy-1);
	cout << VueCalcul.GetTitre();
	VueCalcul.Tablo(depx,depy,VueCalcul.GetLarge(),VueCalcul.GetHaut()); // Affichage cadre pour calculs
	
	

	int x = 6;
	int y = 4;

	VueCalcul.Gotoxy(6,4);
	for(int t=1;t<49;t++){         			// controle du contenu de la structure
		VueCalcul.Gotoxy(x,y);

		cout << "N°" << tirage[t].numero << " Note = " << tirage[t].note << endl;
		y++;
		if(y == 20){
			x+= 23;
			y = 4;
		}			
	}

	getch();
	VueCalcul.Effacer();

	

	VueCalcul.SetTitre(" CALCUL DES SORTIES CHANCE PROBABLES "); // titre
	VueCalcul.Gotoxy(xtitre,depy-1);
	cout << VueCalcul.GetTitre();
	VueCalcul.Tablo(depx,depy,VueCalcul.GetLarge(),VueCalcul.GetHaut()); // Affichage cadre pour calculs

	x = 6;
	y = 4;

	VueCalcul.Gotoxy(6,4);
	for(int t=1;t<=
10;t++){         			// controle du contenu de la structure
		VueCalcul.Gotoxy(x,y);

		cout << "N°" << tirchance[t].numero << " Note = " << tirchance[t].note << endl;
		y++;
					
	}
	getch();
	

	// _______ Tri et affichage des sorties par probabilité décroissante

	

	// ---------------- TRACE DU CADRE DU TRI DES NOTES

	depx = 2; // Point de départ horizontal du tracé du tablo
	depy = 1; // Point de départ vertical du tracé du tablo
	
	VueCalcul.SetTitre("AFFICHAGE DES NOTES TIRAGE TRIEES "); // titre
	sizetitre = VueCalcul.GetTitre().size();
	xtitre = (VueCalcul.GetLarge() - sizetitre)/2;

	//system("clear");
	VueCalcul.Effacer();

	VueCalcul.Gotoxy(xtitre,depy-1);
	cout << VueCalcul.GetTitre();
	VueCalcul.Tablo(depx,depy,VueCalcul.GetLarge(),VueCalcul.GetHaut()); // Affichage cadre pour calculs
	

	// ------------ tri à bulle des tirages ----------------------

	int i;	
	
	
	int longueur = 50; //49
	float tampon = 0;
	int tampnum = 0;
	bool permut;

	do {
			// hypothèse : le tableau est trié
			permut = false;
			for (int i = 1; i < longueur; i++) {
				// Teste si 2 éléments successifs sont dans le bon ordre ou non
				if (tirage[i].note < tirage[i+1].note) { //> pour ordre décroissant
					// s'ils ne le sont pas, on échange leurs positions
					
					tampnum = tirage[i].numero;
					tirage[i].numero = tirage[i+1].numero;
					tirage[i+1].numero = tampnum;

					tampon = tirage[i].note;
					tirage[i].note = tirage[i+1].note;
					tirage[i+1].note = tampon;
					
					permut = true;
				}
			}
		} while (permut);
	
	

	/* lecture du tableau trié
	for(i=0; i<longueur; i++){
		cout << endl << " - tirage[" << i << "].note = " << tirage[i].note << endl
		<< " - tirage[" << i << "].numero = " << tirage[i].numero << endl  ;
		
	}
	*/

	x = 6;
	y = 3;VueCalcul.Effacer();

	VueCalcul.Gotoxy(xtitre,depy-1);
	cout << VueCalcul.GetTitre();
	VueCalcul.Tablo(depx,depy,VueCalcul.GetLarge(),VueCalcul.GetHaut()); // Affichage cadre pour calculs

	VueCalcul.Gotoxy(6,4);
	for(i=1; i<longueur; i++){        			// affichage du contenu trié de la structure
		VueCalcul.Gotoxy(x,y);

		cout << "N°" << tirage[i].numero << " Note = " << tirage[i].note << endl;
		y++;
		if(y == 20){
			x+= 23;
			y = 3;
		}			
	}

	getch();


	// ------------ tri à bulle des tirchances ----------------------

	VueCalcul.Effacer();

	VueCalcul.SetTitre("AFFICHAGE DES NOTES CHANCE TRIEES "); // titre
	VueCalcul.Gotoxy(xtitre,depy-1);
	cout << VueCalcul.GetTitre();
	VueCalcul.Tablo(depx,depy,VueCalcul.GetLarge(),VueCalcul.GetHaut()); // Affichage cadre pour calculs	
	
	
	longueur = 10;
	tampon = 0;
	tampnum = 0;
	

	do {
			// hypothèse : le tableau est trié
			permut = false;
			for (i = 1; i < longueur; i++) {
				// Teste si 2 éléments successifs sont dans le bon ordre ou non
				if (tirchance[i].note < tirchance[i+1].note) { //> pour ordre décroissant
					// s'ils ne le sont pas, on échange leurs positions
					
					tampnum = tirchance[i].numero;
					tirchance[i].numero = tirchance[i+1].numero;
					tirchance[i+1].numero = tampnum;

					tampon = tirchance[i].note;
					tirchance[i].note = tirchance[i+1].note;
					tirchance[i+1].note = tampon;
					
					permut = true;
				}
			}
		} while (permut);
	
	

	/* lecture du tableau trié
	for(i=0; i<longueur; i++){
		cout << endl << " - tirage[" << i << "].note = " << tirage[i].note << endl
		<< " - tirage[" << i << "].numero = " << tirage[i].numero << endl  ;
		
	}
	*/

	x = 6;
	y = 3;

	VueCalcul.Gotoxy(6,4);
	for(i=1; i<=longueur; i++){        			// affichage du contenu trié de la structure
		VueCalcul.Gotoxy(x,y);

		cout << "N°" << tirchance[i].numero << " Note = " << tirchance[i].note << endl;
		y++;
			
	}

	getch();

	

	// ------------ AFFICHAGE DES 6 NOMBRES PROBALES ----------------------

	VueCalcul.SetTitre("AFFICHAGE DES NOMBRES PROBABLES "); // titre
	sizetitre = VueCalcul.GetTitre().size();
	xtitre = (VueCalcul.GetLarge() - sizetitre)/2;

	//system("clear");
	VueCalcul.Effacer();

	VueCalcul.Gotoxy(xtitre+4,depy-1);
	cout << VueCalcul.GetTitre();
	VueCalcul.Tablo(depx,depy,VueCalcul.GetLarge(),9); // Affichage cadre pour calculs
	
	VueCalcul.Gotoxy(11,5);	

	string numproba = " ";
	int tmp = 0;
	

	for(i=1; i<6; i++){        			// affichage du contenu trié de la structure		
		cout << " N°" << tirage[i].numero << " -" ;	
		tmp = tirage[i].numero;
		numproba += std::to_string(tmp);
		numproba += "-";						
	}

	int numchance = tirchance[1].numero;
	numproba += std::to_string(tirchance[1].numero);	
	
	cout << "---- N° chance = " << numchance ;	

	//-------------- Sauvegarde de la combinaison probable dans proba.csv ----------------

	ofstream prob("ProbaNum.csv");    

	if(!prob)
    	{
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
    	}

    prob << numproba;            //Transfert de chaine string vers le flux out----- 
	prob.close();	

	VueCalcul.Gotoxy(9,8);	

	cout << "--- Combinaison probable sauvegardéee dans ProbaNum.csv ---" << endl << endl;
	

	//getch();
	
	
	//======================= 2ème copie de la structure dans m_content ==============

	Loto::SetContent("");	
	//cout     << "m_content:"       << m_content << endl;


	string actuel = "";

	for ( int t=1;t<=49;t++){		
			
			actuel += to_string(t)  ;				
			actuel.append(";");
			actuel += to_string(tirage[t].reussite) ;
			actuel.append(";");
			actuel += to_string(tirage[t].formactuel);
			actuel.append(";");
			actuel += to_string(tirage[t].ecartmaxi);
			actuel.append(";");
			actuel += to_string(tirage[t].ecartactuel);
			actuel.append(";");
			actuel += to_string(0);
			actuel += "\n";
			
	}

	Loto::SetContent(actuel);
	//cout     << "m_content:\n\n"       << m_content << endl;

	//getch();
	
	//======================= 2ème copie de la structure tirchance dans m_chance ==============

	Loto::SetChance("");	
	//cout     << "m_chance:"       << m_chance << endl;

	actuel = "";

	for (int n=1;n<=10;n++){		
			
			actuel += to_string(n)  ;				
			actuel.append(";");
			actuel += to_string(tirchance[n].reussite) ;
			actuel.append(";");
			actuel += to_string(tirchance[n].formactuel);
			actuel.append(";");
			actuel += to_string(tirchance[n].ecartmaxi);
			actuel.append(";");
			actuel += to_string(tirchance[n].ecartactuel);
			actuel.append(";");
			actuel += to_string(0);
			actuel += "\n";
			
	}

	Loto::SetChance(actuel);
	//cout     << "m_chance:\n\n"       << m_chance << endl;
	
	//getch();
	//VueCalcul.Effacer();
	return;

}

//_________________________________________SAUVER____________________________________________


void Loto::Sauver(string nomFich,string nomFichance, string nomFichsort){

	//------------------------------- test déjà enregistré

    ifstream rdin(nomfichdate);     	 // Lecture du fichier "savedate" dans le flux in

    if(!rdin)
    {
        cout << "FICHIER test sauvegarde NON TROUVÉ !!\nProbLoto va s'arrêter.";
        exit(0);
    }

    stringstream rdout;            //Création d'un flux string en sortie
    rdout << rdin.rdbuf();           //Transfert de chaine contenue dans le flux in, vers le flux string
    string datesave = rdout.str();  //copie du contenu du flux in dans un objet string exploitable

    rdin.close();

    if(datesave == jour){
		system("clear");
        cout << "Les données ont déjà été sauvegardées! \nAutoLoto va s'arrêter." << endl;
        exit(0);
    }

    cout << "sauvegardes en cours" << endl << endl;


    //------------------------------- savedate.txt

    ofstream outdate (nomfichdate);     // Lecture du fichier "savedate.txt" dans le flux outdate

    if(!outdate)
    {
        cout << "FICHIER test sauvegarde NON TROUVÉ !!\nProbLoto va s'arrêter." << endl;
        exit(0);
    }

    outdate << jour;           //Transfert de chaine contenue dans le flux d'entrée, vers le flux string

    outdate.close();

    cout << "\n\nFICHIER savedate.txt ENREGISTRÉ !!" << endl;

	//------------------


	cout     << "m_content:"       << m_content << endl;
	getch();

	ofstream outloto (nomFich);     // Lecture du fichier nomFich ("loto.csv") dans le flux in

	if(!outloto)
    {
		//cout << "OUVERTURE DU FICHIER IMPOSSIBLE !! " << nomFich << endl;
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
    }

    outloto << m_content;           //Transfert de chaine contenue dans le flux d'entrée, vers le flux string

	outloto.close();

	//-------------------------------


	cout     << "m_chance:"       << m_chance << endl;
	getch();


	ofstream outchance (nomFichance);     // Lecture du fichier "poidata.dat" dans le flux in

	if(!outchance)
    {
		//cout << "OUVERTURE DU FICHIER IMPOSSIBLE !! " << nomFichance << endl;
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
    }

    outchance << m_chance;           //Transfert de chaine contenue dans le flux d'entrée, vers le flux string

	outchance.close();

	/*--------------------------------

	cout     << "m_sort:"       << m_sort << endl;
	getch();

	ofstream outsort (nomFichsort);    

	if(!outsort)
    {
		Alert Conseil;
		Conseil.Tablo("fichier non trouvé");
    }

    outsort << m_sort;           //Transfert de chaine contenue dans le flux d'entrée, vers le flux string
	outsort.close();
	*/

//----------------------------------------------------------------------------------------------------------------



	Alert Sauve;
	Sauve.Tablo("Fichiers sauvegardés.");
}












//==========================fonction getch()=============================


char getch() {
    char buf = 0;
    struct termios old = { 0 };
    fflush(stdout);
    if (tcgetattr(0, &old) < 0) perror("tcsetattr()");
    old.c_lflag    &= ~ICANON;   // local modes = Non Canonical mode
    //old.c_lflag    &= ~ECHO;     // local modes = Disable echo.
    old.c_cc[VMIN]  = 1;         // control chars (MIN value) = 1
    old.c_cc[VTIME] = 0;         // control chars (TIME value) = 0 (No time)
    if (tcsetattr(0, TCSANOW, &old) < 0) perror("tcsetattr ICANON");
    if (read(0, &buf, 1) < 0) perror("read()");
    old.c_lflag    |= ICANON;    // local modes = Canonical mode
    old.c_lflag    |= ECHO;      // local modes = Enable echo.
    if (tcsetattr(0, TCSADRAIN, &old) < 0) perror ("tcsetattr ~ICANON");
    return buf;
 }



 
