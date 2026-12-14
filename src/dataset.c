#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dataset.h"

dataset *creaDataset(int n, int dim) {
    dataset *d = malloc(sizeof(dataset));
    if (d == NULL) return NULL;

    d->n = n;
    d->dim = dim;

    d->labels = malloc(n * sizeof(int));
    if (d->labels == NULL){
        free(d);
        return NULL;
    }

    d->caracteristique = malloc(n * sizeof(double *));
    if (d->caracteristique == NULL) {
        free(d->labels);
        free(d);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        d->caracteristique[i] = malloc(dim * sizeof(double));
        if (d->caracteristique[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(d->caracteristique[j]);
            }
            free(d->caracteristique);
            free(d->labels);
            free(d);
            return NULL;
        }
        for (int j = 0; j < dim; j++) {
            d->caracteristique[i][j] = 0.0;
        }
        d->labels[i] = 0;
    }
    return d;
}

void libeDataset(dataset *d) {
    if (d == NULL) return;
    
    if (d->caracteristique != NULL) {
        for (int i = 0; i < d->n; i++) {
            free(d->caracteristique[i]);
        }
        free(d->caracteristique);
    }
    
    if (d->labels != NULL) {
        free(d->labels);
    }
    
    free(d);
}

dataset *chargerDataset(char *path){
    // Compter les lignes et colonnes 
    FILE *fd = fopen(path, "r");
    if(fd == NULL){
        fprintf(stderr, "Une erreur lors de l'ouverture d'un fichier\n");
        exit(EXIT_FAILURE);
    }

    char ligne[1024];
    int n = 0;
    int nb_col = 0;

    while(fgets(ligne, sizeof(ligne), fd) != NULL){
        if(ligne[0] == '\n' || ligne[0] == '\r'){
            continue;
        }

        if(n == 0){
            nb_col = 1;
            for(int i = 0; ligne[i] != '\0'; i++){
                if(ligne[i] == ','){
                    nb_col ++;
                }
            }
        }
        n++;
    }

    int dim  = nb_col - 1;

    dataset *d = creaDataset(n, dim);
    if(d == NULL){
        fprintf(stderr, "Erreur d'allocation du dataset\n");
        fclose(fd);
        exit(EXIT_FAILURE);
    }

    // Remplir le dataset 
    rewind(fd);
    int i = 0;

    while(i < n && fgets(ligne, sizeof(ligne), fd) != NULL){
        if(ligne[0] == '\n' || ligne[0] == '\r'){
            continue;
        }
        char *tok = strtok(ligne, ",");
        for(int j =0; j<dim; j++){
            if(tok != NULL){
                d->caracteristique[i][j] = atof(tok);
                tok = strtok(NULL, ",");
            }
        }
        if(tok != NULL){
            d->labels[i] = atoi(tok);
        }
        i++;
    }
    fclose(fd);
    return d;
}

void melanger(dataset *d){
    if(d == NULL){
        return;
    }
    for(int i = d->n-1; i>0; i--){
        int j = rand() %(i+1);
        double *ligneTemp = d->caracteristique[i];
        d->caracteristique[i] = d->caracteristique[j];
        d->caracteristique[j] = ligneTemp;

        int labelTemp = d->labels[i];
        d->labels[i] = d->labels[j];
        d->labels[j] = labelTemp;
    }
}

int separerDataset(dataset *d, double ratio, dataset **train, dataset **test){
    int ntrain = (int)d->n*ratio;
    int ntest = d->n - ntrain;

    
    *train = creaDataset(ntrain, d->dim);
    if(*train == NULL){
        return 1;
    }
    *test = creaDataset(ntest, d->dim);
    if(*test == NULL){
        libeDataset(*train);
        *train = NULL;
        return 1;
    }

    for(int i =0; i<d->n; i++){
        if(i<ntrain){
            for(int j =0; j<d->dim; j++){
                (*train)->caracteristique[i][j] = d->caracteristique[i][j];
            }
            (*train)->labels[i] = d->labels[i];
        }

        else{
            for(int j =0; j<d->dim; j++){
                (*test)->caracteristique[i - ntrain][j] = d->caracteristique[i][j];
            }
            (*test)->labels[i - ntrain] = d->labels[i];
        }
    }
    return 0;
}


normalisation *calculNormalisation(dataset *d){
    normalisation *norma = malloc(sizeof(normalisation));

    norma->dim = d->dim;
    norma->min = malloc(d->dim*sizeof(double));
    norma->max = malloc(d->dim*sizeof(double));

    for(int i =0; i<d->dim; i++){
        norma->min[i] = d->caracteristique[0][i];
        norma->max[i] = d->caracteristique[0][i];
        for(int j=0; j<d->n; j++){
            if(d->caracteristique[j][i] < norma->min[i]){
                norma->min[i] = d->caracteristique[j][i];
            }
            if(d->caracteristique[j][i] > norma->max[i]){
                norma->max[i] = d->caracteristique[j][i];
            }
        }
        
    }
    return norma;
}
void appliqueNormalisation(dataset *d, normalisation *norma){
    for(int i =0; i<d->n; i++){
        for(int j =0; j<d->dim; j++){
            if(norma->max[j] == norma->min[j]){
                d->caracteristique[i][j] = 0.0;
            }
            else{
                d->caracteristique[i][j] = (d->caracteristique[i][j] - norma->min[j])/(norma->max[j] - norma->min[j]);
            }
        }
    }
}
void libeNormalisation(normalisation *norma){
    if(norma == NULL){
        return;
    }
    free(norma->min);
    free(norma->max);
    free(norma);
}