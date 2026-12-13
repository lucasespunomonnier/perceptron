#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "perceptron.h"
#include "dataset.h"
/*
    Alloue dynamiquemennt et initialise un perceptron avce des poids et un biais a 0
    Paramètres: dimin (dimension d'entrée) taux (taux d'apprentissage)
    Retourne un pointeur vers perceptron ou NULL 
*/
perceptron *creaPerceptron(int dimin, double taux){

    if(dimin<= 0){
        return NULL;
    }
    /*Initialisation*/
    perceptron *p = malloc(sizeof(perceptron));
    if(p == NULL){
        return NULL;
    }
    
    p->vectPoids = malloc(dimin*sizeof(double));
    if(p->vectPoids == NULL){
        free(p);
        return NULL;
    }

    p->dimEntree = dimin;
    p->tauxAppren = taux;
    p->biais = 0.0;

    for(int i = 0; i < dimin; i++){
        p->vectPoids[i] = 0.0;
    }
    return p;
}

void libePerceptron(perceptron *p){
    if(p == NULL){
        return;
    }
    else{
        if(p->vectPoids != NULL){
            free(p->vectPoids);
        }
    }
    free(p);
}

double activationsigmoide(double z){
    double sig;
    sig = 1/(1+exp(-z));
    return sig;
}

double prediction(perceptron *p, double *x){
    double somme = 0.0;
    for(int i=0; i<p->dimEntree; i++){
        somme += p->vectPoids[i] * x[i];
    }
    double z = somme + p->biais;
    return activationsigmoide(z);
}

void miseajour(perceptron *p, double *x, int label){
    double y = prediction(p, x);
    for(int i =0; i<p->dimEntree; i++){
        p->vectPoids[i] += p->tauxAppren * (label - y) * x[i];
    }
    p->biais = p->biais + p->tauxAppren * (label - y);
}

void entrainer(perceptron *p, dataset *d, int epoques){
    for(int i =0; i<epoques; i++){
        melanger(d);
        for(int j =0; j<d->n; j++){
            miseajour(p, d->caracteristique[j], d->labels[j]);
        }

    }
}

double calculAccuracy(perceptron *p, dataset *d){
    double bien = 0;
    for(int i =0; i<d->n; i++){
        int classe;
        if(prediction(p, d->caracteristique[i]) >= 0.5){
            classe =1;
        }
        else{
            classe = 0;
        }
        if(classe == d->labels[i]){
            bien = bien +1;
        }
    }
    double resu = bien/d->n;
    return resu;
}


