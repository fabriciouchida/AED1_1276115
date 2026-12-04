/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1557>>
Data        : 04/12/2026
Objetivo    : Imprimir matriz A[i][j] = 2^î+j
Dificuldade : Achar o padrao da sequencia
Uso de IA   : Não utilizada, exceto no commit
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main() {
    int N;

    while (scanf("%d", &N) == 1 && N != 0) {

        // aloca coluna
        int **mat = (int **) malloc(N * sizeof(int *));
        //aloca linha
        for (int i = 0; i < N; i++) {
            mat[i] = (int *) malloc(N * sizeof(int));
        }
        //nao usei calloc pois sera substituido logo em seguida

        // Coloca os valores na matriz
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {

                if (i == 0 && j == 0)
                    mat[i][j] = 1;

                else if (i == 0)
                    mat[i][j] = mat[i][j - 1] * 2;

                else if (j == 0)
                    mat[i][j] = mat[i - 1][j] * 2;

                else
                    mat[i][j] = mat[i - 1][j] * 2;
            }
        }

        // calcula largyura
        int T = 0;
        int maior = mat[N - 1][N - 1];

        while (maior > 0) {
            T++;
            maior /= 10;
        }

        // imprime a matriz
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {

                if (j > 0)
                    printf(" ");

                printf("%*d", T, mat[i][j]);
            }

            printf("\n");
        }

        printf("\n");

        // libera memoria alocada
        for (int i = 0; i < N; i++) {
            free(mat[i]);
        }

        free(mat);
    }

    return 0;
}
