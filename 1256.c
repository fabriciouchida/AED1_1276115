/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1256>>
Data        : 04/12/2026
Objetivo    : implementar operações de uma tabela hash
Dificuldade : Entender o que é uma tabela hash
Uso de IA   : Usada para compreender o conceito de tabela hash e como ela funciona, em C
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *prox;
} No;

// Cria novo nó
No *criarNo(int x) {
    No *novo = (No *) malloc(sizeof(No));

    novo->valor = x;
    novo->prox = NULL;

    return novo;
}

// insere elemento no final da lista encadeada
void inserir(No **lista, int x) {
    No *novo = criarNo(x);

    if (*lista == NULL) {
        *lista = novo;
        return;
    }

    No *atual = *lista;

    while (atual->prox != NULL) {
        atual = atual->prox;
    }

    atual->prox = novo;
}

// imprime a tabela hash
void imprimir(No **tabela, int M) {
    for (int i = 0; i < M; i++) {
        printf("%d -> ", i);

        No *atual = tabela[i];

        while (atual != NULL) {
            printf("%d -> ", atual->valor);
            atual = atual->prox;
        }

        printf("\\\n");
    }
}

// libera a tabela
void liberar(No **tabela, int M) {
    for (int i = 0; i < M; i++) {
        No *atual = tabela[i];

        while (atual != NULL) {
            No *temp = atual;
            atual = atual->prox;
            free(temp);
        }
    }

    free(tabela);
}

int main() {
    int N;
    scanf("%d", &N);

    for (int caso = 0; caso < N; caso++) {

        int M, C;
        scanf("%d %d", &M, &C);

        // aloca a tabela hash
        No **tabela = (No **) calloc(M, sizeof(No *));

        // le e insere a chave, 
        for (int i = 0; i < C; i++) {
            int x;
            scanf("%d", &x);

            int pos = x % M;

            inserir(&tabela[pos], x);
        }

        // imprime a tabela
        imprimir(tabela, M);

        // libera a tabela
        liberar(tabela, M);

        // linha vazia
        if (caso < N - 1) {
            printf("\n");
        }
    }

    return 0;
}
