// verifier tt les securite
// verifier d'avoir tt free et close le fichier
// tt bien commenter
#include"projet.h"

#include"year_data.h"

void initialiserTab(Annee tab[]){ // initialise le tableau 
	for(int i=0; i<20; i++){
		tab[i].year=2005+i; 
		tab[i].nb_total_accident=0; 
		tab[i].indemne=0; 
		tab[i].mort=0; 
		tab[i].blesse_leger=0; 
		tab[i].blesse_grave=0; 
	}
}



int main(int argc, char** argv){
	if(argc!=3){
		printf("erreur dans le nombre d'argument"); 
		exit(1); 
	}
	Annee tab_donnee[20];
	initialiserTab(tab_donnee);  
	FILE* fi=fopen("cy_crash_tech_big_shuffled.csv", "r"); 
	if(fi==NULL){
		exit(2); 
	}
	int a,b,c,d,e,f,g,h,i; 
	char temp[1000]; 
	fgets(temp, 999, fi);
	while(fscanf(fi, "%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&f,&g,&h,&i)==9){
			
			
			
		if(a<2005 || a>2024){
			exit(4); 
		}
		if(f==1){
			 tab_donnee[a-2005].indemne++; 
		}
		else if(f==2){
			 tab_donnee[a-2005].mort++; 
		}
		else if(f==3){
			 tab_donnee[a-2005].blesse_grave++; 
		}
		else{
			 tab_donnee[a-2005].blesse_leger++; 
		}
		if(tab_donnee[a-2005].nb_total_accident<b){
			tab_donnee[a-2005].nb_total_accident=b; 
			
		}
	}
	int x; 
	printf("saisissez l'année que vous voulez consulter: \n"); 
	scanf("%d", &x); 
	printf("le nb total d'accident en %d est %d\n",x,tab_donnee[x-2005].nb_total_accident); 
	printf("le nb de victimes indemnes en %d est: %d \n",x, tab_donnee[x-2005].indemne); 
	printf("le nb de victimes mortes en %d est: %d \n",x, tab_donnee[x-2005].mort); 
	printf("le nb de victimes blessées gravement en %d est: %d \n",x, tab_donnee[x-2005].blesse_grave); 
	printf("le nb de victimes blessées légèrement en %d est: %d \n",x, tab_donnee[x-2005].blesse_leger); 
	fclose(fi); 
	return 0; 
}
