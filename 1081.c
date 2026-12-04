/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1081>>
Data        : 04/12/2026
Objetivo    : Fazer o DFS imprimir o caminho
Dificuldade : Bem dificil. Fiz uma versao modifiada da rotina PathR pois nao estava conseguindo encaixar ela, mas segue a mesma logica
Uso de IA   : Utilizada para me dar uma ideia inicial do problema e me mostrar como funciona PathR
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

typedef struct {
    int adj[MAX][MAX];
    int visitado[MAX];
} Grafo;

void dfs(Grafo *g, int v, int profundidade) {
    g->visitado[v] = 1;

    for (int i = 0; i < MAX; i++) {
        if (g->adj[v][i] == 1) {

            if (!g->visitado[i]) {
                // Imprime a aresta que leva ao novo vértice
                for (int j = 0; j < profundidade; j++)
                    printf("  ");

                printf("%d-%d pathR(G,%d)\n", v, i, i);

                // Continua a busca a partir do novo vértice
                dfs(g, i, profundidade + 1);
            } else {
                // Aresta para um vértice já visitado
                for (int j = 0; j < profundidade; j++)
                    printf("  ");

                printf("%d-%d\n", v, i);
            }
        }
    }
}

int main() {
    int N, V, E;

    scanf("%d", &N);

    for (int caso = 1; caso <= N; caso++) {
        scanf("%d %d", &V, &E);

        Grafo g = {0};

        for (int i = 0; i < E; i++) {
            int u, v;
            scanf("%d %d", &u, &v);

            g.adj[u][v] = 1;
        }

        printf("Caso %d:\n", caso);

        for (int i = 0; i < V; i++) {
            if (!g.visitado[i]) {
                int encontrou = 0;

                // Verifica se o vértice possui alguma aresta
                for (int j = 0; j < V; j++) {
                    if (g.adj[i][j]) {
                        encontrou = 1;
                        break;
                    }
                }

                if (encontrou) {
                    dfs(&g, i, 1);
                    printf("\n");
                }
            }
        }

        //if (caso < N)
            //printf("\n"); //estava dando presentation error, mas deixei aqui para historico
    }

    return 0;
}
