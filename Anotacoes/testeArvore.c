#include <stdio.h>
#include <stdlib.h>

typedef struct No{
    int info;
    struct no *esq;
    struct no *dir;
}No;

No* criarNo(int valor){
    No *c = (No *) malloc (sizeof(No));
    if (c == NULL) return NULL;
    c->info = valor;
    c->dir = NULL;
    c->esq = NULL;
    return c;
}

No* inserirNo(No* raiz, int valor){
    if (raiz == NULL) return criarNo(valor);
    if(valor < raiz->info){
        inserirNo(raiz->esq, valor);
    }
    if(valor > raiz->info){
        inserirNo(raiz->dir, valor);
    }
    return raiz;
}

void imprimirEmOrdem(No* raiz){
    if (raiz != NULL){
        imprimirEmOrdem(raiz->esq);
        printf("%d", raiz->info);
        imprimirEmOrdem(raiz->dir);
    }
}

int main(){
    int n[5];
    No *raizPratica = (No *) malloc (sizeof(No));
    for (int i = 0; i < 5; i++){
        scanf("%d", n[i]);
        inserirNo(raizPratica, n[i]);
    }
    imprimirEmOrdem(raizPratica);

}
