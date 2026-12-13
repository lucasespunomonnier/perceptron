#ifndef PERCEPTRON_H
#define PERCEPTRON_H
#include "dataset.h"
typedef struct perceptron_s{
    int dim;
    double *vectPoids;
    double biais;
    int dimEntree;
    double tauxAppren;
}perceptron;

perceptron *creaPerceptron(int dimin, double taux);
void libePerceptron(perceptron *p);
double activationsigmoide(double z);
double prediction(perceptron *p, double *x);
void miseajour(perceptron *p, double *x, int label);
void entrainer(perceptron *p, dataset *d, int epoques);
double calculAccuracy(perceptron *p, dataset *d);
#endif