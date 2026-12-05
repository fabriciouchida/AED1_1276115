/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1148>>
Data        : 05/12/2026
Objetivo    : MEnor tempo necessario para entregar cartas entre cidades sabendo que ha custo 0 em cidades do mesmo pais
Dificuldade : É um grafo direcionado. Alem do mais, é necessario rodar o dijkiastra denovo em cada cidade 
Uso de IA   : Usada para orientacao, logica do problema e como lidar com as cidades de mesmo pais
-------------------------------------------------------------------------- */
#include <stdio.h>

#define MAX 505
#define INF 1000000000

int grafo[MAX][MAX];
int distInicial[MAX][MAX];
int distFinal[MAX][MAX];

// Dijkstra usando matriz de adjacência
void dijkstra(int origem, int n, int dist[]) {

    int visitado[MAX] = {0};

    // Inicializa as distâncias
    for (int i = 1; i <= n; i++)
        dist[i] = INF;

    dist[origem] = 0;

    for (int i = 1; i <= n; i++) {

        int u = -1;
        int menor = INF;

        // Escolhe o vértice não visitado mais próximo
        for (int j = 1; j <= n; j++) {
            if (!visitado[j] && dist[j] < menor) {
                menor = dist[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        visitado[u] = 1;

        // Relaxamento das arestas
        for (int v = 1; v <= n; v++) {

            if (!visitado[v] && grafo[u][v] != INF) {

                int novo = dist[u] + grafo[u][v];

                if (novo < dist[v])
                    dist[v] = novo;
            }
        }
    }
}

int main() {

    int N, E;

    while (scanf("%d %d", &N, &E) == 2 && (N || E)) {

        // Inicializa o grafo
        for (int i = 1; i <= N; i++) {
            for (int j = 1; j <= N; j++) {
                if (i == j)
                    grafo[i][j] = 0;
                else
                    grafo[i][j] = INF;
            }
        }

        // Lê os acordos postais
        for (int i = 0; i < E; i++) {

            int X, Y, H;
            scanf("%d %d %d", &X, &Y, &H);

            if (H < grafo[X][Y])
                grafo[X][Y] = H;
        }

        // PRIMEIRA ETAPA:
        // Dijkstra a partir de todas as cidades
        for (int i = 1; i <= N; i++)
            dijkstra(i, N, distInicial[i]);

        // SEGUNDA ETAPA:
        // Identifica cidades do mesmo país
        for (int i = 1; i <= N; i++) {
            for (int j = 1; j <= N; j++) {

                if (distInicial[i][j] != INF &&
                    distInicial[j][i] != INF) {

                    // Comunicação eletrônica instantânea
                    grafo[i][j] = 0;
                }
            }
        }

        // TERCEIRA ETAPA:
        // Dijkstra novamente com as conexões gratuitas
        for (int i = 1; i <= N; i++)
            dijkstra(i, N, distFinal[i]);

        // Consultas
        int K;
        scanf("%d", &K);

        while (K--) {

            int O, D;
            scanf("%d %d", &O, &D);

            if (distFinal[O][D] == INF)
                printf("Nao e possivel entregar a carta\n");
            else
                printf("%d\n", distFinal[O][D]);
        }

        printf("\n");
    }

    return 0;
}
