// verifier securité
// ajt buffer
// vider la memoire 
#include<stdio.h>
#include<stdlib.h>

typedef struct victime{
	int age; 
	int type_victime; 
	int severite; 
	int genre; 
	struct victime* suivant; 
}Victime; 

typedef struct vehicule{
	Victime* liste_victime; 
	int vehicule_id; 
	int type_trajet; 
	struct vehicule* suivant;
}Vehicule;

typedef struct arbre{
	Vehicule* liste_vehicule; 
	long accident_id; 
	struct arbre* fg;
	struct arbre* fd; 
	int eq;
}Arbre; 

typedef Arbre* pArbre;

pArbre creationArbre(long accident_id){
	pArbre n=malloc(sizeof(Arbre)); 
	if(n==NULL){
		exit(1); 
	}
	n->vehicule_id=accident_id; 
	n->liste_victime=NULL; 
	n->fg=NULL; 
	n->fd=NULL; 
	n->eq=0; 
	return n;
}


int max(int a, int b,int c){
	
	if( a> b && a> c){
		return a;
	}
	if(b>c && b > a){
		return b;
	
	}
	return c; 

}


int min(int a, int b,int c){
	
	if( a< b && a< c){
		return a;
	}
	if(b<c && b < a){
		return b;
	
	}
	return c; 

}

pArbre rotationDroite(pArbre a){
	int eq_a, eq_p; 
	pArbre pivot=a->fg; 
	a->fg=pivot->fd;
	pivot->fd=a; 
	eq_a=a->eq; 
	eq_p=pivot->eq; 
	a->eq=eq_a-min(eq_p, 0, 0)+1; 
	pivot->eq=max(eq_a+2, eq_a+(eq_p+2), eq_p+1); 
	a=pivot; 
	return a;  
}

pArbre rotationGauche(pArbre a){
	int eq_a, eq_p; 
	pArbre pivot=a->fd; 
	a->fd=pivot->fg;
	pivot->fg=a; 
	eq_a=a->eq; 
	eq_p=pivot->eq; 
	a->eq=eq_a-max(eq_p, 0, 0)-1; 
	pivot->eq=min(eq_a-2, eq_a+(eq_p-2), eq_p-1); 
	a=pivot; 
	return a;  
}

pArbre doubleRotationDroite(pArbre a){
	
	a->fg=rotationGauche(a->fg); 
	a=rotationDroite(a); 
	return a; 
}

pArbre doubleRotationGauche(pArbre a){
	a->fd=rotationDroite(a->fd); 
	a=rotationGauche(a); 
	return a; 
}

pArbre equilibrage(pArbre a){
	if(a->eq==-2){
		if(a->fg->eq== 1){
			a=doubleRotationDroite(a); 
		}
		else{
			a=rotationDroite(a); 
		}
	}
	if(a->eq==2){
		a=a->fd->eq== -1 ? doubleRotationGauche(a) : rotationGauche(a); 
	}
	return a; 
}

pArbre insertAVL_rec(pArbre a, long accident_id, int* h){ 
	if(a==NULL){
	*h=1; 
		return creationArbre(accident_id); 
	}
	if(accident_id < a->accident_id){
		a->fg=insertAVL_rec(a->fg, accident_id, h); 
		*h=-(*h); 
	}
	else if(accident_id > a->accident_id){
		a->fd=insertAVL_rec(a->fd, accident_id, h); 
	}
	else{
		*h=0; 
	}
	a->eq= a->eq +*h;
	a=equilibrage(a);
	if(a->eq ==0){
		*h=0;
	}
	else{
		*h=1;
	}
	return a;
}


int main(int argc, char** argv){
	if(argc!=3){ // ajt des securités pour verifier que ce qu'on ecrit quand on execute est juste 
		printf("erreur dans le nombre d'argument"); 
		exit(1); 
	}
	pArbre pliste=NULL; // arbre vide
	FILE* fi=fopen("cy_crash.csv", "r"); 
	if(fi==NULL){
		printf("erreur ouverture fichier");
		exit(2); 
	}
	int a,b,c,d,e,f,g,h,i;
	char temp[1000]; 
	fgets(temp, 999, fi);
	int j=0; 
	while(fscanf(fi, "%d;%d;%d;%d;%d;%d;%d;%d;%d",&a,&b,&c,&d,&e,&f,&g,&h,&i)==9){
		 long accident_id = (long)a*1000000+(long)b;
		 pliste=insertAVL_rec(pliste, accident_id, &j);
	}
	fclose(fi); 
	
	return 0; 
}



