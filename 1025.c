/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1025>>
Data        : 04/12/2026
Objetivo    : busca binária de marbles
Dificuldade : ordenação
Uso de IA   : indicação da função qsort()
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int comparar(const void *a, const void *b) {
    int x = *(int *)a;
    int y = *(int *)b;

    return (x > y) - (x < y);
}

// busca binaria
int buscaBinaria(int *v, int N, int x) {
    int inicio = 0;
    int fim = N - 1;
    int resposta = -1;

    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;

        if (v[meio] == x) {
            resposta = meio;
            fim = meio - 1;
        }
        else if (v[meio] < x) {
            inicio = meio + 1;
        }
        else {
            fim = meio - 1;
        }
    }

    return resposta;
}

int main() {
    int N, Q;
    int caso = 1;

    while (scanf("%d %d", &N, &Q) == 2 && (N != 0 || Q != 0)) {

        int *v = (int *) malloc(N * sizeof(int));

        for (int i = 0; i < N; i++) {
            scanf("%d", &v[i]);
        }

        //organiza em ordem crescente
        qsort(v, N, sizeof(int), comparar);

        printf("CASE# %d:\n", caso++);

        for (int i = 0; i < Q; i++) {
            int x;
            scanf("%d", &x);

            int pos = buscaBinaria(v, N, x);

            if (pos != -1) {
                printf("%d found at %d\n", x, pos + 1);
            }
            else {
                printf("%d not found\n", x);
            }
        }

        free(v);
    }

    return 0;
}
