/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1172>>
Data        : 04/12/2026
Objetivo    : Substituir cada valor vazio ou negativo por 1. Usando apenas ponteiros
Dificuldade : Entender a lógica detras dos ponteiros e ter a sacada de usar p + i
Uso de IA   : Não utilizada, exceto no commit
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int *p = (int *) malloc(10 * sizeof(int));//aloca pra n usar colchetes

    // le os numeros
    for (int i = 0; i < 10; i++) {
        scanf("%d", p + i);
    }

    // substitui os valores por 1.
    for (int i = 0; i < 10; i++) {
        if (*(p + i) <= 0) {
            *(p + i) = 1;
        }
    }

    // imprime
    for (int i = 0; i < 10; i++) {
        printf("X[%d] = %d\n", i, *(p + i));
    }

    free(p);

    return 0;
}
