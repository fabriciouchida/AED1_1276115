/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1195>>
Data        : 05/12/2026
Objetivo    : Criar uma arvore, e imprimir em notacao prefixa infixa e posfixa
Dificuldade : Nenhuma
Uso de IA   : Commit github
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct no {//estrutura
    int valor;
    struct no *esq;
    struct no *dir;
} No;

//cria no, mas nao insere
No *criarNo(int x) {
    No *novo = (No *) malloc(sizeof(No));

    novo->valor = x;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

//insere na arvore
No *inserir(No *raiz, int x) {

    if (raiz == NULL)
        return criarNo(x);

    if (x < raiz->valor)
        raiz->esq = inserir(raiz->esq, x);
    else
        raiz->dir = inserir(raiz->dir, x);

    return raiz;
}
//ordem raiz esquerda direita
void prefixo(No *raiz) {
    if (raiz != NULL) {
        printf(" %d", raiz->valor);
        prefixo(raiz->esq);
        prefixo(raiz->dir);
    }
}
//ordem esquerda raiz direita
void infixo(No *raiz) {
    if (raiz != NULL) {
        infixo(raiz->esq);
        printf(" %d", raiz->valor);
        infixo(raiz->dir);
    }
}
//ordem esquerda direita raiz
void posfixo(No *raiz) {
    if (raiz != NULL) {
        posfixo(raiz->esq);
        posfixo(raiz->dir);
        printf(" %d", raiz->valor);
    }
}
//percorro toda arvore e libero, de tras pra frente usando recursao
void liberar(No *raiz) {
    if (raiz != NULL) {
        liberar(raiz->esq);
        liberar(raiz->dir);
        free(raiz);
    }
}

int main() {

    int C, N, x;

    scanf("%d", &C);

    for (int caso = 1; caso <= C; caso++) {

        No *raiz = NULL;

        scanf("%d", &N);

        for (int i = 0; i < N; i++) {
            scanf("%d", &x);
            raiz = inserir(raiz, x);
        }

        printf("Case %d:\n", caso);

        printf("Pre.:");
        prefixo(raiz);
        printf("\n");

        printf("In..:");
        infixo(raiz);
        printf("\n");

        printf("Post:");
        posfixo(raiz);
        printf("\n\n");

        liberar(raiz);
    }

    return 0;
}
