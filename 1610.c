/* --------------------------------------------------------------------------
Disciplina  : Algoritmo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 18/11/2026
Objetivo    : Verifica se existe um ciclo nas dependencias representadas por um grafo direcionado.
Dificuldade : Representar o problema como um grafo e usar busca em profundidade (DFS) para detectar ciclos.
Uso de IA   : Usada para corrigir o problema "Memory limit exceeded". A matriz de adjacencia ocupava muita memoria; foi substituida por uma lista de adjacencia.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

#define MAX 10005

typedef struct No
{
    int destino;
    struct No *prox;
} No; // No de uma lista de adjacencia

No *graph[MAX];
int estado[MAX]; // 0: nao visitado, 1: na pilha atual da DFS, 2: totalmente explorado

void inserir(int a, int b) // Adiciona a aresta direcionada de a para b
{
    No *novo = (No *)malloc(sizeof(No));

    novo->destino = b;
    novo->prox = graph[a];
    graph[a] = novo;
}

int dfs(int v)
{
    estado[v] = 1; // Marca v como parte do caminho atual da DFS

    No *atual = graph[v];

    while (atual != NULL)
    {
        int u = atual->destino;

        if (estado[u] == 1) // A aresta volta ao caminho atual, portanto existe um ciclo
            return 1;

        if (estado[u] == 0 && dfs(u)) // A busca a partir de u encontrou um ciclo
            return 1;

        atual = atual->prox;
    }

    estado[v] = 2; // Todos os vizinhos foram explorados sem encontrar ciclo
    return 0;
}

int main(void)
{
    int T, N, M, A, B;

    scanf("%d", &T);

    while (T--)
    {
        scanf("%d %d", &N, &M);

        for (int i = 1; i <= N; i++) // Reinicializa o grafo e os estados para este caso de teste
        {
            graph[i] = NULL;
            estado[i] = 0;
        }

        for (int i = 0; i < M; i++) // Le as M arestas do grafo
        {
            scanf("%d %d", &A, &B);
            inserir(A, B);
        }

        int ciclo = 0; // Ainda nao foi encontrado nenhum ciclo

        for (int i = 1; i <= N; i++)
        {
            if (estado[i] == 0 && dfs(i)) // Inicia a busca em cada componente ainda nao visitado
            {
                ciclo = 1;
                break;
            }
        }

        printf("%s\n", ciclo ? "SIM" : "NAO");

        for (int i = 1; i <= N; i++) // Libera a lista de adjacencia de cada vertice
        {
            No *atual = graph[i];

            while (atual != NULL)
            {
                No *temp = atual;
                atual = atual->prox;
                free(temp);
            }
        }
    }

    return 0;
}
