#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "perceptron.h"
#include "dataset.h"

int main() {
    printf("Début du main\n");
    srand(time(NULL));
    
    dataset *ds = chargerDataset("data/champignons200.csv");
    printf("n = %d | dim = %d \n", ds->n, ds->dim);
    for(int i =0; i<(ds->n); i++){
        for(int j =0; j<(ds->dim); j++){
            printf("%g ", ds->caracteristique[i][j]);
        }
        printf("-> label %d \n", ds->labels[i]);
    }    

    perceptron *p = creaPerceptron(ds->dim, 0.1);
    if (p == NULL) {
        fprintf(stderr, "Erreur d'allocation du perceptron.\n");
        return EXIT_FAILURE;
    }
    printf("Perceptron créé avec succès.\n");


    dataset *train = NULL;
    dataset *test = NULL;
    separerDataset(ds, 0.8, &train, &test);

    printf("Calcul de la precision\n");
    printf("Accuracy avant enrainement %.2f\n", calculAccuracy(p, ds));
    entrainer(p, ds, 1000);
    printf("Accuracy après entrainement %.2f\n", calculAccuracy(p, ds));
    printf("Poids: ");
    for(int i=0; i<p->dimEntree; i++){
        printf(" %.4f", p->vectPoids[i]);
    }
    printf("\nBiais: %.4f\n", p->biais);






    libeDataset(ds);
    libePerceptron(p);
 
    printf("Fin du main, mémoire libérée.\n");
    return EXIT_SUCCESS;
}