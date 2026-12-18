#ifndef DATASET_H
#define DATASET_H 
typedef struct dataset_s{
    int n;
    int dim;
    double **caracteristique;
    int *labels;
}dataset;
typedef struct normalisation_s{
    int dim;
    double *min;
    double *max;
}normalisation;

/*
Fonction de création de Dataset
    Reçois 
        un entier n c'est le nombre d'exemples 
        un entier dim c'est le nombre de caracteristiques
    Fait 
        alloue dynamiquement de l'espace 
        initialise le poids à 0 
        initialise le biais à 0
    Renvoies 
        un pointeur vers une structure dataset 
    Memoire 
        utilisation de malloc pour allouer de l'espace mémoire, l'utilisateur doit appeler libeDataset pour liberer l'espace 
*/
dataset *creaDataset(int n, int dim);

/*
Fonction de libération de Dataset 
    Reçois
        un pointeur vers une structure dataset d
    Fait
        libere toute la mémoire allouée en commencant par le contenu puis la structure
    Renvoie 
        ne renvoie rien
    Memoire
        rien a signaler 
*/
void libeDataset(dataset *d);

/*
Fonction de chargement de dataset
    Reçois
        une chaine de caractere path, un chemin d'accès vers fichier contenant un jeu de données 
    Fait 
        1. ouvrir le fichier et gérer l’échec d’ouverture ;
        2. déterminer dim à partir de la première ligne (nombre de colonnes moins une pour le
        label) ;
        3. déterminer n (nombre de lignes non vides) — par exemple par une première lecture
        complète, puis un retour au début du fichier ;
        4. allouer la structure et ses tableaux ;
        5. relire le fichier pour remplir caractéristiques et labels, en vérifiant que chaque ligne
        a bien le nombre de colonnes attendu ;
        6. fermer le fichier, et libérer tout ce qui a été alloué en cas d’erreur.
    Renvoie 
        un pointeur vers une structure dataset 
    Memoire
        comme pour la fonction creaDataset, l'appelant doit apres utilisation, liberer l'espace memoire avec la fonction libeDataset
*/
dataset *chargerDataset(char *path);

/*
Fonction pour melanger l'ordre des exemples d'un dataset en place 
    Reçois 
        un pointeur vers dataset d 
    Fait
        melange en place l'odre des exemples d'un dataset avec l'algorithme de Fisher Yates
    Renvoie
        ne renvoie rien, melange en place 
    Memoire
        rien a signaler 
*/
void melanger(dataset *d);

/*
Fonction pour separer un dataset en deux parties
    Reçois
        un pointeur vers dataset d 
        un entier ratio
        un pointeur vers dataset train
        un pointeur vers dataset test
    Fait
        separe un dataset d en deux parties (train et test) en fonction du ratio
        les (int)n*ratio premiers exemples vont dans train et les n-(int)n*ratio derniers exemples vont dans test  
    Renvoie
        ne renvoie rien mais modifie en place les dataset train et test
*/
int separerDataset(dataset *d, double ratio, dataset **train, dataset **test);

/*
Fonction de normalisation 
    Recois 
        un pointeur vers dataset d 
    Fait 
        calcule les parametres de normalisation d'un dataset donné 
    Renvoie 
        un pointeur vers une structure normalisation 
    Memoire 
        l'appelant doit liberer l'espace memoire avec la fonction libeNormalisation 
*/
normalisation *calculNormalisation(dataset *d);

/*
Fonction d'application de normalisation
    Recois 
        un pointeur vers structure dataset d
        un pointeur vers structure normalisation norma 
    Fait 
        applique la normalisation (x-min)/(max-min)a chaque valeurs d'un dataset en place 
    Renvoie 
        ne renvoie rien 
*/
void appliqueNormalisation(dataset *d, normalisation *norma);

/*
Fonction de liberation d'une structure normalisation 
    Recois 
        un pointeur vers normalisation norma 
    Fait 
        libere la memoire des parametres de normalisation 
    Renvoie 
        ne renvoie rien 
*/
void libeNormalisation(normalisation *norma);
#endif