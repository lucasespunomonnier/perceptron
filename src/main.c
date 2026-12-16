#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "perceptron.h"
#include "dataset.h"

int main(int argc, char *argv[]) {
    if (argc < 2){
        fprintf(stderr,"comment utiliser les commandes\n");
        fprintf(stderr,"<chemin du fichier de données> <nombres d'époques> <taux d'apprentissage> <ratio d'entrainement> <normalisation>\n");
        return 1;
    }

    
    int epoques = 1000;
    double lr = 0.1;
    double ratio_entrainement = 1.0;
    int normalisation = 0;

    char *chemin = argv[1];

    if(argc > 2){
        sscanf(argv[2], "%d", &epoques);
    }

    if(argc >3){
        sscanf(argv[3], "%lf", &lr);
    }

    if(argc > 4){
        sscanf(argv[4], "%lf", &ratio_entrainement);
    }

    if(argc > 5){
        sscanf(argv[5], "%d", &normalisation);
    }
    
    srand(time(NULL));


    printf("Début du main\n");

    
    dataset *ds = chargerDataset(chemin);
    printf("n = %d | dim = %d \n", ds->n, ds->dim);
    for(int i =0; i<(ds->n); i++){
        for(int j =0; j<(ds->dim); j++){
            printf("%g ", ds->caracteristique[i][j]);
        }
        printf("-> label %d \n", ds->labels[i]);
    }    

    perceptron *p = creaPerceptron(ds->dim, lr);
    if (p == NULL) {
        fprintf(stderr, "Erreur d'allocation du perceptron.\n");
        return EXIT_FAILURE;
    }
    printf("Perceptron créé avec succès.\n");


    printf("Calcul de la precision :\n");
    printf("    Accuracy avant enrainement %.2f\n", calculAccuracy(p, ds));
    entrainer(p, ds, epoques);
    printf("    Accuracy après entrainement %.2f\n", calculAccuracy(p, ds));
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