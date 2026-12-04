/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1548>>
Data        : 04/12/2026
Objetivo    : organizar alunos por nota, contar quantos ficaram parados
Dificuldade : bubble sort decrescente
Uso de IA   : Não utilizada, exceto no commit
-------------------------------------------------------------------------- */
#include <stdio.h>

int main() {
    int N;
    scanf("%d", &N);

    while (N--) {
        int M;
        int v[1000], ordenado[1000];

        scanf("%d", &M);

        // ler a ordem inicial
        for (int i = 0; i < M; i++) {
            scanf("%d", &v[i]);
            ordenado[i] = v[i];
        }

        // Bubble Sort decrescente
        for (int i = 0; i < M - 1; i++) {
            for (int j = 0; j < M - 1 - i; j++) {

                if (ordenado[j] < ordenado[j + 1]) {
                    int aux = ordenado[j];
                    ordenado[j] = ordenado[j + 1];
                    ordenado[j + 1] = aux;
                }
            }
        }

        // Contar estudantes que ficaram na mesma posição
        int iguais = 0;

        for (int i = 0; i < M; i++) {
            if (v[i] == ordenado[i]) {
                iguais++;
            }
        }

        printf("%d\n", iguais);
    }

    return 0;
}
