/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1069>>
Data        : 04/12/2026
Objetivo    : Formar diamantes <> usando pilha descartando grãos de areia .
Dificuldade : Similar ao de montar parenteses. Como ja havia feito o de parenteses antes, não passei por grandes dificuldades
Uso de IA   : Não utilizada, exceto no commit
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

#define MAX 1001

typedef struct {
    char dados[MAX];
    int topo;
} Pilha;

// Inicializa a pilha
void inicializar(Pilha *p) {
    p->topo = -1;
}

// checa se a pilha ta vazia
int vazia(Pilha *p) {
    return p->topo == -1;
}

// Push na pilha
void push(Pilha *p, char c) {
    p->topo++;
    p->dados[p->topo] = c;
}

// Pop na pilha
void pop(Pilha *p) {
    if (!vazia(p)) {
        p->topo--;
    }
}

int main() {
    int N;
    char linha[MAX];

    scanf("%d", &N);

    while (N--) {
        scanf("%s", linha);

        Pilha p;
        inicializar(&p);

        int diamantes = 0;

        for (int i = 0; linha[i] != '\0'; i++) {

            if (linha[i] == '<') {
                push(&p, '<');
            }

            else if (linha[i] == '>') {//se fecha diamante faz pop e adiciona
                if (!vazia(&p)) {
                    pop(&p);
                    diamantes++;
                }
            }
        }

        printf("%d\n", diamantes);
    }

    return 0;
}
