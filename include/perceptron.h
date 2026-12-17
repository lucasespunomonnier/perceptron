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


double activationsigmoide(double z);
double prediction(perceptron *p, double *x);
void miseajour(perceptron *p, double *x, int label);
void entrainer(perceptron *p, dataset *d, int epoques);
double calculAccuracy(perceptron *p, dataset *d);
void calculMatriceConfusion(perceptron *p, dataset *d, bool classePos, matriceConfusion *matrice);
double calculAccuracyMatrice(matriceConfusion *matrice);
double calculPrecisionMatrice(matriceConfusion *matrice);
double calculRappelMatrice(matriceConfusion *matrice);
double calculF1Matrice(matriceConfusion *matrice);
#endif