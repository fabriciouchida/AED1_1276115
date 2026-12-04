/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1162>>
Data        : 04/12/2026
Objetivo    : bubble sort para organizar trens
Dificuldade : entender o que o problema tava pedindo
Uso de IA   : Não utilizada, exceto no commit
-------------------------------------------------------------------------- */
#include <stdio.h>

int main() {
    int N;
    scanf("%d", &N);

    while (N--) {
        int L;
        int v[50];

        scanf("%d", &L);
        
        //preenche vagões
        for (int i = 0; i < L; i++) {
            scanf("%d", &v[i]);
        }

        int trocas = 0;

        // Bubble Sort
        for (int i = 0; i < L - 1; i++) {
            for (int j = 0; j < L - 1 - i; j++) {

                if (v[j] > v[j + 1]) {
                    int aux = v[j];
                    v[j] = v[j + 1];
                    v[j + 1] = aux;

                    trocas++;
                }
            }
        }

        printf("Optimal train swapping takes %d swaps.\n", trocas);
    }

    return 0;
}
