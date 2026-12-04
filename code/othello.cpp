#include <iostream>
#include <cstdlib>

#include "infoPlayer.h"
#include "othello.h"

void initTab(char tab[],int nb){
	for(int i=0;i<nb*nb;i++){
		if((i==((nb/2-1)*nb+nb/2))||(i==(nb/2*nb+nb/2-1))){
			tab[i]='X';
		}else if((i==((nb/2-1)*nb+nb/2-1))||(i==(nb/2*nb+nb/2))){
			tab[i]='O';
		}else{
			tab[i]='.';
		}
	}
}


void affichageTab(char tab[],int nb, Player p1, Player p2){
	//la marge
	std::string marge=" ";
	if(nb>9){
		marge="  ";
	}else if(nb>99){
		marge="   ";
	}
	std::cout<<" "+marge;

	for(int i=0;i<nb;i++){
		//affichage des numÃ©ros de colonne
		if(nb>9){
			if((i+1)<=9){
				std::cout<<(i+1)<<"  ";
			}else if((i+1)<=99){
				std::cout<<(i+1)<<' ';
			}else{
			std::cout<<(i+1);
			}
		}else{
			std::cout<<(i+1)<<marge;
		}
	}
	for(int i=0;i<nb*nb;i++){
		if((i)%nb==0){
			std::cout<<std::endl;
			//affichage des numÃ©ros de lignes
			if(nb>9){
				if(i/nb+1<=9){
					std::cout<<(i/nb+1)<<"  ";
				}else if(i/nb+1<=99){
					std::cout<<(i/nb+1)<<' ';
				}else{
				std::cout<<(i/nb+1);
				}
			}else{
				std::cout<<(i/nb+1)<<marge;
			}
		}
		if(tab[i] == 'X'){
			std::cout<<p1.color<<tab[i]<<"\033[0m"<<marge;
		}else if (tab[i] == 'O'){
			std::cout<<p2.color<<tab[i]<<"\033[0m"<<marge;
		}else{
			std::cout<<tab[i]<<marge;
		}
	}
}

void retourneLigne(char tab[],int idep,int ifin,char symbole){
	for(int i=idep;i<=ifin;i++){
		tab[i]=symbole;
	}
}

void retourneColonne(char tab[],int idep,int ifin,char symbole,int nb){
	for(int i=idep;i<=ifin;i+=nb){
		tab[i]=symbole;
	}
}

void retourneDiagonaleGD(char tab[],int idep,int ifin,char symbole,int nb){
	for(int i=idep;i<=ifin;i+=nb+1){
		tab[i]=symbole;
	}
}

void retourneDiagonaleDG(char tab[],int idep,int ifin,char symbole,int nb){
	for(int i=idep;i<=ifin;i+=nb-1){
		tab[i]=symbole;
	}
}

void cascade(char tab[],int nb,int ipion,char symbole){
	//prend en parametre le tableau,sa taille et l'indice et le symbole du dernier pion jouÃ©
	//et retourne(dans le sens change de sens) les cases Ã  retourner
	//on verifie la case adjacente 
	if((ipion+1<nb*nb)&&(tab[ipion+1]!=symbole)){
		//verifie toute la ligne Ã  droite du pion, s'arrete Ã  case vide ou Ã  multiple de nb
		for(int i=ipion+1;(i%nb!=0)&&(tab[i]!='.');i++){
			if(tab[i]==symbole){
				retourneLigne(tab,ipion,i,symbole);
				break;
			}
		}
	}
	if((ipion-1>=0)&&(tab[ipion-1]!=symbole)){
		//verifie toute la ligne Ã  gauche du pion, s'arrete Ã  case vide ou Ã  multiple de nb-1
		for(int i=ipion-1;((i+1)%nb!=0)&&(tab[i]!='.');i--){
			if(tab[i]==symbole){
				retourneLigne(tab,i,ipion,symbole);
				break;
			}
		}
	}
	if((ipion+nb<nb*nb)&&(tab[ipion+nb]!=symbole)){
		for(int i=ipion+nb;(i<nb*nb)&&(tab[i]!='.');i+=nb){
			if(tab[i]==symbole){
				retourneColonne(tab,ipion,i,symbole,nb);
				break;
			}
		}
	}
	if((ipion-nb>=0)&&(tab[ipion-nb]!=symbole)){
		for(int i=ipion-nb;(i>=0)&&(i<nb*nb)&&(tab[i]!='.');i-=nb){
			if(tab[i]==symbole){
				retourneColonne(tab,i,ipion,symbole,nb);
				break;
			}
		}
	}
	if((ipion+nb+1<nb*nb)&&(tab[ipion+nb+1]!=symbole)){
		for(int i=ipion+nb+1;(i<nb*nb)&&(tab[i]!='.');i+=nb+1){
			if(tab[i]==symbole){
				retourneDiagonaleGD(tab,ipion,i,symbole,nb);
				break;
			}
		}
	}
	if((ipion-nb-1>=0)&&(tab[ipion-nb-1]!=symbole)){
		for(int i=ipion-nb-1;(i>=0)&&(i<nb*nb)&&(tab[i]!='.');i-=nb-1){
			if(tab[i]==symbole){
				retourneDiagonaleGD(tab,i,ipion,symbole,nb);
				break;
			}
		}
	}
	if((ipion+nb-1<nb*nb)&&(tab[ipion+nb-1]!=symbole)){
		for(int i=ipion+nb-1;(i<nb*nb)&&(tab[i]!='.');i+=nb-1){
			if(tab[i]==symbole){
				retourneDiagonaleDG(tab,ipion,i,symbole,nb);
				break;
			}
		}
	}
	if((ipion-nb+1>=0)&&(tab[ipion-nb+1]!=symbole)){
		for(int i=ipion-nb-1;(i>=0)&&(i<nb*nb)&&(tab[i]!='.');i-=nb-1){
			if(tab[i]==symbole){
				retourneDiagonaleDG(tab,i,ipion,symbole,nb);
				break;
			}
		}
	}	
}

bool adjacence(char tab[],int nb,int ipion,char symbole){
	//un coup est valide si la case est vide et qu'une direction contient
	//au moins un pion adverse suivi d'un pion Ã  soi
	if(tab[ipion]!='.'){
		return false;
	}
	int pas[8]={1,-1,nb,-nb,nb+1,-nb-1,nb-1,-nb+1};
	//8 dirrections
	for(int k=0;k<nb;k++){
		int i=ipion;
		int compte=0;
		bool boucle=true;
		while(boucle){
			int suivant=i+pas[k];
			//Ã©cart de colonne entre deux cases consÃ©cutives : plus de 1 = on a changÃ© de bord
			int dcol=suivant%nb-i%nb;
			if(dcol<0){
				//valeur absolue de dcol
				dcol=-dcol;
			}
			if((suivant<0)||(suivant>=nb*nb)||(dcol>1)){
				boucle=false;
				break;
			}
			i=suivant;
			if(tab[i]=='.'){
				boucle=false;
				break;
			}
			if(tab[i]==symbole){
				if(compte>0){
					return true;
				}
				boucle=false;
				break;
			}
			compte++;
		}
	}
	return false;
}

void ecriture(char tab[],int ipion,char symbole){
	//Formule pour obtenir l'indice de tableau Ã  partir des coordonnÃ©es
	//(y-1)*nb+(x-1)
	tab[ipion]=symbole;
}

void alternance(char &cara){
	if(cara=='X'){
		cara='O';
	}else{
		cara='X';
	}
}

bool veriFin(char tab[],int nb){
	for(int i=0;i<nb*nb;i++){
		if(tab[i]=='.'){
			return false;
		}
	}
	return true;
}

void victoire(char tab[],int nb, Player & p1, Player & p2){
	int X=0,O=0;
	for(int i=0;i<nb*nb;i++){
		if(tab[i]=='X'){
			X++;
		}else if(tab[i]=='O'){
			O++;
		}
	}
	std::cout<<p1.color<<"X\033[0m:"<<X<<p2.color<<" O\033[0m:"<<O<<std::endl;
	if(X>O){
		p1.win+=1;
		std::cout<<p1.color<<p1.pseudo<<"\033[0m a gagne\n";
	}else if(O>X){
		p2.win+=1;
		std::cout<<p2.color<<p2.pseudo<<"\033[0m a gagne\n";
	}else{
		std::cout<<"egalite\n";
	}
}

bool jeuPossible(char tab[],int nb,char symbole){
	bool possible=false;
	for(int i=0;(i<nb*nb)&&(possible==false);i++){
		possible=adjacence(tab,nb,i,symbole);
	}
	return possible;
}
int changerTaille(){
	int taille;
	std::cout<<"Entrez la taille du tableau";
    std::cin>>taille;
	return taille;
}
int end(){
    int retour;

	std::cin.ignore();
    std::cout<<"Rejouer ?\n1- oui\n0- non \n"<<std::endl;
    std::cin>>retour;
    
    if(retour != 1){
        retour = 0;
    }
    std::system("cls");
    return retour;
}

void othello(Player & p1, Player & p2){
	//nb est Ã©gal au nombre de colonne et de ligne
	//on le met au carrÃ© pour optenir le nombre de case
	char currentchar='X';
	int nb=changerTaille();
	char tab[nb*nb];
	bool fin=false;
	int ipion,x,y;
	initTab(tab,nb);
	while(fin==false){
		//clear la console
		std::system("cls");
		affichageTab(tab,nb,p1,p2);
		std::cout<<std::endl;
		if(currentchar == 'X'){
			std::cout<<p1.color<<p1.pseudo<<"\033[0m,vous etes les "<<currentchar<<" entrez les coordonnees:"<<std::endl;
		}else{
			std::cout<<p2.color<<p2.pseudo<<"\033[0m,vous etes les "<<currentchar<<" entrez les coordonnees:"<<std::endl;
		}
		std::cin>>x;
		std::cin>>y;
		//pour arreter le programe sans finir la partie
		ipion=(y-1)*nb+(x-1);
		if(jeuPossible(tab,nb,currentchar)){
			if(x>=1 && x<=nb && y>=1 && y<=nb){
			if((adjacence(tab,nb,ipion,currentchar))&&(tab[ipion]=='.')){
				ecriture(tab,ipion,currentchar);
				cascade(tab,nb,ipion,currentchar);
				alternance(currentchar);
			}
			}else{
				std::cout<<"coup non valide"<<std::endl;
			}
		}else{
			std::cout<<"aucun coup possible"<<std::endl;
			alternance(currentchar);
			//verifie que l'autre joueur peut jouer,sinon c'est la fin
			if(jeuPossible(tab,nb,currentchar)!=true){
				fin=true;
			}
		}
		fin=veriFin(tab,nb);
	}
	std::system("cls");
	affichageTab(tab,nb,p1,p2);
	victoire(tab,nb, p1, p2);
	if(end() == 1){
        othello(p1, p2);
    }
}