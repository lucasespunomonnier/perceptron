#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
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
    int normaliser = 0;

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
        sscanf(argv[5], "%d", &normaliser);
    }
    
    srand(time(NULL));

    printf("Début du main\n");

    dataset *ds = chargerDataset(chemin);
    if(ds == NULL){
        return 1;
    }
    printf("n = %d et dim = %d\n", ds->n, ds->dim);

    // Séparation train/test 
    dataset *train;
    dataset *test;
    if(ratio_entrainement < 1.0){
        train = NULL;
        test = NULL;
        if(separerDataset(ds, ratio_entrainement, &train, &test) != 0){
            fprintf(stderr, "Impossible de séparer de dataset \n");
            libeDataset(ds);
            return 1;
        }
        printf("Le dataset a été séparé (%d champignons pour train et %d champignons pour test)\n", train->n, test->n);
    }
    else{
        train = ds;
        test = NULL;
    }

    // Normalisation 
    normalisation *norma = NULL;
    if(normaliser == 1){
        norma = calculNormalisation(train);
        appliqueNormalisation(train, norma);
        if(test != NULL){
            appliqueNormalisation(test, norma);
        }
    }

    perceptron *p = creaPerceptron(ds->dim, lr);
    if (p == NULL){
        fprintf(stderr, "Erreur d'allocation du perceptron\n");
        libeNormalisation(norma);
        if(test != NULL){
            libeDataset(train);
            libeDataset(test);
        }
        libeDataset(ds);
        return 1;
    }


    printf("Calcul de la precision :\n");
    printf("    Accuracy train avant entrainement %lf\n", calculAccuracy(p, train));
    entrainer(p, train, epoques);
    printf("    Accuracy train après entrainement %lf\n", calculAccuracy(p, train));
    printf("    Accuracy test %lf\n", calculAccuracy(p, test));

    printf("Poids: ");
    for(int i=0; i<p->dimEntree; i++){
        printf(" %lf", p->vectPoids[i]);
    }
    printf("\n");
    printf("Biais: %lf\n", p->biais);

    if(test != NULL){
        matriceConfusion matrice;
        bool classePos = true;
        calculMatriceConfusion(p, test, classePos, &matrice);
        printf("Matrice de confusion\n");
        printf("    TP = %d     FN = %d\n", matrice.TP, matrice.FN);
        printf("    FP = %d     TN = %d\n", matrice.FP, matrice.TN);
        printf("Mesures\n");
        printf("    Accuracy: %lf\n", calculAccuracyMatrice(&matrice));
        printf("    Précision: %lf\n", calculPrecisionMatrice(&matrice));
        printf("    Rappel: %lf\n", calculRappelMatrice(&matrice));
        printf("    Score F1: %lf\n", calculF1Matrice(&matrice));
    }

    libePerceptron(p);
    libeNormalisation(norma);
    if(test != NULL){
        libeDataset(train);
        libeDataset(test);
    }    
    libeDataset(ds);

    printf("Fin du main, mémoire libérée.\n");
    return 0;
}