/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : <<<Fabrício Ribeiro Uchida>>>
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<1085>>
Data        : 05/12/2026
Objetivo    : encontrar sequencia de palavra que conecte duas linguagens com menos caracteres possiveis
Dificuldade : Levar em consideração as varias restriçoes. Fazer o heap, uso do long long
Uso de IA   : Pedi para ela me dar um norte de como resolver. A lógica que era necessaria para resolver. Fui conversando com ela ao longo da resolucao
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LANG 4005
#define MAX_EDGE 4005
#define MAX_STATE (MAX_LANG * 26)
#define INF 4000000000000000000LL

typedef struct {
    int to;
    int cost;
    int letter;
    int next;
} Edge;

typedef struct {
    int state;
    long long dist;
} Item;

typedef struct {
    Item *v;
    int size;
    int capacity;
} Heap;

char idiomas[MAX_LANG][51];
int qtdIdiomas;

Edge edges[2 * MAX_EDGE];
int head[MAX_LANG];
int qtdArestas;

long long dist[MAX_STATE];

/* Procura um idioma ou cadastra um novo */
int obterIdioma(char *nome) {
    for (int i = 0; i < qtdIdiomas; i++) {
        if (strcmp(idiomas[i], nome) == 0)
            return i;
    }

    strcpy(idiomas[qtdIdiomas], nome);
    return qtdIdiomas++;
}

/* Adiciona uma aresta na lista de adjacencia */
void adicionarAresta(int u, int v, int custo, int letra) {
    edges[qtdArestas].to = v;
    edges[qtdArestas].cost = custo;
    edges[qtdArestas].letter = letra;
    edges[qtdArestas].next = head[u];

    head[u] = qtdArestas++;
}

/* Insere um elemento no heap minimo */
void inserirHeap(Heap *h, int state, long long d) {
    if (h->size == h->capacity) {
        h->capacity *= 2;
        h->v = (Item *) realloc(h->v,
                                h->capacity * sizeof(Item));
    }

    int i = h->size++;

    while (i > 0) {
        int pai = (i - 1) / 2;

        if (h->v[pai].dist <= d)
            break;

        h->v[i] = h->v[pai];
        i = pai;
    }

    h->v[i].state = state;
    h->v[i].dist = d;
}

/* Remove o menor elemento do heap */
Item removerHeap(Heap *h) {
    Item menor = h->v[0];
    Item ultimo = h->v[--h->size];

    int i = 0;

    while (2 * i + 1 < h->size) {
        int filho = 2 * i + 1;

        if (filho + 1 < h->size &&
            h->v[filho + 1].dist < h->v[filho].dist) {
            filho++;
        }

        if (ultimo.dist <= h->v[filho].dist)
            break;

        h->v[i] = h->v[filho];
        i = filho;
    }

    if (h->size > 0)
        h->v[i] = ultimo;

    return menor;
}

/* Dijkstra considerando idioma e letra anterior */
long long dijkstra(int origem, int destino) {
    int totalEstados = qtdIdiomas * 26;

    for (int i = 0; i < totalEstados; i++)
        dist[i] = INF;

    Heap h;
    h.size = 0;
    h.capacity = 1024;
    h.v = (Item *) malloc(h.capacity * sizeof(Item));

    /*
       Inicializacao:
       podemos usar qualquer palavra que saia
       do idioma de origem.
    */
    for (int e = head[origem]; e != -1; e = edges[e].next) {
        int letra = edges[e].letter;
        int estado = edges[e].to * 26 + letra;
        long long custo = edges[e].cost;

        if (custo < dist[estado]) {
            dist[estado] = custo;
            inserirHeap(&h, estado, custo);
        }
    }

    long long resposta = INF;

    while (h.size > 0) {
        Item atual = removerHeap(&h);

        int estado = atual.state;
        long long custoAtual = atual.dist;

        if (custoAtual != dist[estado])
            continue;

        int idioma = estado / 26;
        int letraAnterior = estado % 26;

        /* Chegamos ao idioma de destino */
        if (idioma == destino) {
            resposta = custoAtual;
            break;
        }

        /* Percorre as palavras ligadas ao idioma atual */
        for (int e = head[idioma]; e != -1; e = edges[e].next) {
            int novaLetra = edges[e].letter;

            /* Duas palavras consecutivas nao podem
               comecar com a mesma letra */
            if (novaLetra == letraAnterior)
                continue;

            int vizinho = edges[e].to;
            int novoEstado = vizinho * 26 + novaLetra;

            long long novoCusto = custoAtual + edges[e].cost;

            if (novoCusto < dist[novoEstado]) {
                dist[novoEstado] = novoCusto;

                inserirHeap(&h, novoEstado, novoCusto);
            }
        }
    }

    free(h.v);

    return resposta;
}

int main() {
    int M;

    while (scanf("%d", &M) == 1 && M != 0) {
        char O[51], D[51];

        scanf("%50s %50s", O, D);

        qtdIdiomas = 0;
        qtdArestas = 0;

        for (int i = 0; i < MAX_LANG; i++)
            head[i] = -1;

        int origem = obterIdioma(O);
        int destino = obterIdioma(D);

        for (int i = 0; i < M; i++) {
            char I1[51], I2[51], P[51];

            scanf("%50s %50s %50s", I1, I2, P);

            int u = obterIdioma(I1);
            int v = obterIdioma(I2);

            int custo = strlen(P);
            int letra = P[0] - 'a';

            adicionarAresta(u, v, custo, letra);
            adicionarAresta(v, u, custo, letra);
        }

        long long resposta = dijkstra(origem, destino);

        if (resposta == INF)
            printf("impossivel\n");
        else
            printf("%lld\n", resposta);
    }

    return 0;
}
