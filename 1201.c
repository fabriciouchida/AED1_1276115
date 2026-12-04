/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1201>>
Data        : 04/12/2026
Objetivo    : Fazer várias operações de BST (Binary Search Tree)
Dificuldade : Se trata de um algoritmo trabalhoso, mas não é dificil
Uso de IA   : Não utilizada, exceto no commit
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int valor;
    struct node *esq;
    struct node *dir;
} No;

typedef No* Arvore;

// Cria Nó
Arvore criarNo(int x) {
    Arvore novo = (Arvore) malloc(sizeof(No));

    novo->valor = x;
    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

// Insere um elemento na árvore comforme o valor
Arvore inserir(Arvore r, int x) {
    if (r == NULL)
        return criarNo(x);

    if (x < r->valor)
        r->esq = inserir(r->esq, x);
    else if (x > r->valor)
        r->dir = inserir(r->dir, x);

    return r;
}

// busca um elemento
int buscar(Arvore r, int x) {
    if (r == NULL)
        return 0;

    if (x == r->valor)
        return 1;

    if (x < r->valor)
        return buscar(r->esq, x);

    return buscar(r->dir, x);
}

// Encontra o maior da esquerda. Vai pra esquerda depois segue à direita.
Arvore maiorEsquerda(Arvore r) {
    Arvore atual = r->esq;

    while (atual->dir != NULL)
        atual = atual->dir;

    return atual;
}

// Remove um elemento da árvore
Arvore remover(Arvore r, int x) {
    if (r == NULL)
        return NULL;

    if (x < r->valor) {
        r->esq = remover(r->esq, x);
    }
    else if (x > r->valor) {
        r->dir = remover(r->dir, x);
    }
    else {
        // Caso 1: é uma folha, logo basta remover
        if (r->esq == NULL && r->dir == NULL) {
            free(r);
            return NULL;
        }

        // Caso 2: tem filho apenas na direita
        if (r->esq == NULL) {
            Arvore temp = r->dir;
            free(r);
            return temp;
        }

        //Caso 3: tem filho apenas na esquerda
        if (r->dir == NULL) {
            Arvore temp = r->esq;
            free(r);
            return temp;
        }

        // Caso 2: duas crianças
        // Substitui com maior valor da esquerda (infixa)
        Arvore pred = maiorEsquerda(r);

        r->valor = pred->valor;
        r->esq = remover(r->esq, pred->valor);
    }

    return r;
}

// Prefixa: raiz esquerda direita
void prefixa(Arvore r) {
    if (r == NULL)
        return;

    printf("%d", r->valor);

    if (r->esq != NULL || r->dir != NULL)
        printf(" ");

    prefixa(r->esq);

    if (r->esq != NULL && r->dir != NULL)
        printf(" ");

    prefixa(r->dir);
}

// Infixa: esquerda raiz direita
void infixa(Arvore r, int *primeiro) {
    if (r == NULL)
        return;

    infixa(r->esq, primeiro);

    if (!(*primeiro))
        printf(" ");

    printf("%d", r->valor);
    *primeiro = 0;

    infixa(r->dir, primeiro);
}

// pos fixa: Esquerda, direita, raiz
void posfixa(Arvore r, int *primeiro) {
    if (r == NULL)
        return;

    posfixa(r->esq, primeiro);
    posfixa(r->dir, primeiro);

    if (!(*primeiro))
        printf(" ");

    printf("%d", r->valor);
    *primeiro = 0;
}

// Libera arvore inteira
void liberar(Arvore r) {
    if (r == NULL)
        return;

    liberar(r->esq);
    liberar(r->dir);
    free(r);
}

int main() {
    Arvore raiz = NULL;

    char comando[20];
    int n;
    //interface
    while (scanf("%s", comando) != EOF) {

        if (strcmp(comando, "I") == 0) {
            scanf("%d", &n);
            raiz = inserir(raiz, n);
        }

        else if (strcmp(comando, "R") == 0) {
            scanf("%d", &n);
            raiz = remover(raiz, n);
        }

        else if (strcmp(comando, "P") == 0) {
            scanf("%d", &n);

            if (buscar(raiz, n))
                printf("%d existe\n", n);
            else
                printf("%d nao existe\n", n);
        }

        else if (strcmp(comando, "INFIXA") == 0) {
            int primeiro = 1;
            infixa(raiz, &primeiro);
            printf("\n");
        }

        else if (strcmp(comando, "PREFIXA") == 0) {
            int primeiro = 1;
            // Pre-order traversal
            // Print values separated by spaces
            prefixa(raiz);
            printf("\n");
        }

        else if (strcmp(comando, "POSFIXA") == 0) {
            int primeiro = 1;
            posfixa(raiz, &primeiro);
            printf("\n");
        }
    }

    liberar(raiz);

    return 0;
}
