#include <stdio.h>
#include <stdlib.h>

typedef struct No{
    int info;
    struct No *prox;
}No;

void pushFila(No **fim, int info){
    No *c = (No *) malloc (sizeof(No));
    if(c == NULL) return 1;
    c->info = info;
    c->prox = NULL;
    (*fim)->prox = c;
    *fim = c;
}

void pushPilha(No **cabeca, int info){
    No *c = (No *) malloc (sizeof(No));
    if(c == NULL) return 1;
    c->info = info;
    c->prox = (*cabeca)->prox;
    (*cabeca)->prox = c;
}

void popComeco(No **cabeca){
    if(*cabeca == NULL || (*cabeca)->prox == NULL) return;
    No *removed = (*cabeca)->prox;
    No *proxprox = ((*cabeca)->prox)->prox;
    (*cabeca)->prox = proxprox;
    free(removed);

}

void inserirFinal(No **cabeca, int x){
    No *NovoNo = (No *) malloc (sizeof(No));
    if(NovoNo == NULL) return;
    No *c = *cabeca;
    while (c->prox != NULL){
        c = c->prox;
    }
    NovoNo->info = x;
    NovoNo->prox = NULL;
    c->prox = NovoNo;
}

void popFinal(No *cabeca){
    if (cabeca->prox == NULL) return;
    No *lixo = cabeca;
    No *adiante = lixo->prox;
    while (adiante->prox != NULL){
        lixo = lixo->prox;
        adiante = adiante->prox;
    }
    lixo->prox = NULL;
    free(adiante);

    
}

void criaVetor(int n, int **v){
    if (n<=0) return;
    *v = (int *) malloc (n*sizeof(int));
    if (*v == NULL) return;
}

int insereVetor(int **v, int i, int val, int n) {
    int *p = realloc(*v, (n + 1) * sizeof(int));
    if (p == NULL) return 0;

    *v = p;

    for (int j = n; j > i; j--) {
        (*v)[j] = (*v)[j - 1];
    }

    (*v)[i] = val;
    return 1;
}
int removeVetor(int **v, int i, int n) {
    if (v == NULL || *v == NULL || i < 0 || i >= n)
        return 0;

    for (int j = i; j < n - 1; j++) {
        (*v)[j] = (*v)[j + 1];
    }

    int *p = realloc(*v, (n - 1) * sizeof(int));

    if (p != NULL) {
        *v = p;
    }

    return 1;
}