#ifndef PERCEPTRON_H
#define PERCEPTRON_H
#include "dataset.h"
typedef struct perceptron_s{
    double *vectPoids;
    double biais;
    int dimEntree;
    double tauxAppren;
}perceptron;
typedef struct matriceConfusion_s{
    int TP;
    int TN; 
    int FP;
    int FN;
}matriceConfusion;



/*
Fonction de création de Perceptron
    Reçois 
        un entier dimin c'est la dimension d'entrée du perceptron 
        un double taux c'est le taux d'apprentissage du perceptron
    Fait 
        alloue dynamiquement de l'espace 
        initialise le poids à 0 
        initialise le biais à 0
    Renvoies 
        un pointeur vers une structure perceptron 
    Memoire 
        utilisation de malloc pour allouer de l'espace mémoire, l'utilisateur doit appeler libePerceptron pour liberer l'espace 
*/
perceptron *creaPerceptron(int dimin, double taux);


/*
Fonction de libération de Perceptron 
    Reçois
        un pointeur vers une structure perceptron p
    Fait
        libere toute la mémoire allouée en commencant par le contenu puis la structure
    Renvoie 
        ne renvoie rien
    Memoire
        rien a signaler 
*/
void libePerceptron(perceptron *p);

/*
Fonction d'activation sigmoide 
    Recois 
        un double z 
    Fait 
        calcule σ(z) = 1 / (1 + e^(-z))
    Renvoie 
        renvoie σ(z) 
*/
double activationsigmoide(double z);

/*
Fonction de prediction 
    Recois 
        un pointeur vers perceptron 
        un pointeur vers double 
    Fait 
        calcule z = wx +b
    Renvoie 
        renvoie σ(z) comprise entre ]0; 1[
*/
double prediction(perceptron *p, double *x);

/*
Fonction de mise a jour 
    Recois 
        un pointeur vers perceptron
        un pointeur vers double x 
        un label entier 
    Fait 
        met a jour le poids et le biais pour un exemple (x, label)
    Renvoie 
        ne renvoie rien 
*/
void miseajour(perceptron *p, double *x, int label);

/*
Fonction d'entrainement 
    Recois 
        un pointeur vers perceptron
        un pointeur vers dataset 
        un nombre entier d'époques
    Fait
        repete l'apprentissage pendant un nombre d'époques donné
    Renvoie
        ne renvoie rien 
*/
void entrainer(perceptron *p, dataset *d, int epoques);

/*
Fonction de calcule d'accuracy 
    Recois 
        un pointeur vers perceptron
        un pointeur vers dataset 
    Fait 
        calcule l'accuracy d'un perceptron sur un dataset 
    Renvoie 
        renvoie un double compris entre 0.0 et 1.0
*/
double calculAccuracy(perceptron *p, dataset *d);

/*
Fonction de calcule de matrice de confusion 
    Recois 
        un pointeur vers perceptron p 
        un pointeur vers dataset 
        un booleen classePos 
        un pointeur vers matriceConfusion matrice 
    Fait 
        calcule les parametres de matrice (->TN ->TP ->FN ->FP)
    Renvoie
        ne renvoie rien 
*/
void calculMatriceConfusion(perceptron *p, dataset *d, bool classePos, matriceConfusion *matrice);

/*
Fonction de calcul d'accuracy de matrice 
    Calcule et renvoie (TP + TN) / (TP + FP + TN + FN)
*/
double calculAccuracyMatrice(matriceConfusion *matrice);

/*
Fonction de calcul et de precision de matrice 
    Calcule et renvoie TP / (TP + FP)
*/
double calculPrecisionMatrice(matriceConfusion *matrice);

/*
Fonction de calcul de rappel matrice 
    Calcule et renvoie TP / (TP + FN)
*/
double calculRappelMatrice(matriceConfusion *matrice);

/*
Fonction de calcul du score F1 de matrice
    Calcule et renvoie 2 * (Précision * Rappel) / (Précision + Rappel)
*/
double calculF1Matrice(matriceConfusion *matrice);
#endif