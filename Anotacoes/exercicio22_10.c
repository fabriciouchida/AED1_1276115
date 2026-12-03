#include <stdio.h>
#include <stdlib.h>


typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No* criarNo(int valor) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        perror("Erro ao alocar memória");
        exit(EXIT_FAILURE);
    }
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

No* inserir(No *raiz, int valor) {
    // Caso-base: se a subárvore está vazia, cria e retorna o novo nó
    if (raiz == NULL) {
        return criarNo(valor);
    }

    // Regras de inserção na ABB
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }

    return raiz;
}


void emOrdem(No *raiz) {
    if (raiz != NULL) {
        emOrdem(raiz->esq);        // Visita subárvore esquerda
        printf("%d ", raiz->valor); // Visita o nó atual
        emOrdem(raiz->dir);        // Visita subárvore direita
    }
}


void liberarArvore(No *raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);
        free(raiz);
    }
}


int main(void) {
    No *raiz = NULL;
    int valor;

    for (int i = 0; i < 5; i++) {
        if (scanf("%d", &valor) == 1) {
            raiz = inserir(raiz, valor);
        }
    }

    emOrdem(raiz);
    printf("\n");

    liberarArvore(raiz);

    return 0;
}