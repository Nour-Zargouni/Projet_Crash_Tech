
typedef struct{
	int age;
	int type;
	int gravité;
}Victime;

typedef struct chainon{
	Victime vict;
	struct *chainon suivant;
}Chainon;

Chainon* creationListeVictime(Victime v){
	Chainon* n=malloc(sizeof(Chainon)); 
	if(n==NULL){
		exit(1); 
	}
	n->vict=v; 
	n->suivant=NULL; 
	return n; 
}

Chainon* insertVictime(Chainon* pliste, Victime v){
	if(pliste==NULL){
		return pliste=creationListeVictime(v); 
	}
	if(pliste->vict==v){
			printf(" Victime déjà présente dans la liste chainée \n"); 
			return pliste; 
		}
	Chainon* p1=pliste; 
	Chainon* n=creationListeVictime(v); 
	while(p1->suivant!=NULL){
		if(p1->vict==v){
			printf(" Victime déjà présente dans la liste chainée \n"); 
			return p1; 
		}
		p1=p1->suivant; 
	}
	p1->suivant=n; 
	n=p1; 
}

typedef struct{
	int vehicule_id;
	int type_trajet;
	Chainon* 
	
}Vehicule
