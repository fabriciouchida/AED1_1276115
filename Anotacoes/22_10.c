/*
Árvores - remoção

Raiz:

        10
       /  \
      5    15
     / \   / \
    3   7 12 18

Remover um nó folha (sem filhos): é trivial, basta remover o nó e ajustar o ponteiro do pai 
para NULL.

Remover um nó com um filho: basta remover o nó e ajustar o ponteiro do pai para apontar para 
o filho do nó removido.

Remover um nó com dois filhos: é necessário encontrar o sucessor ou predecessor do nó a ser 
removido,copiar o valor do sucessor/predecessor para o nó a ser removido e, em seguida,
remover o sucessor/predecessor (que será um nó folha ou com um filho):

    Ou pegar o maior valor da subárvore esquerda (predecessor) 
    Ou o menor valor da subárvore direita (sucessor).


arvore RemoveRaiz (arvore raiz) {

    if (raiz == NULL) {
        return NULL;
    }

    // Caso 1: Nó folha
    if (raiz->esq == NULL && raiz->dir == NULL) {
        free(raiz);
        return NULL;
    }

    // Caso 2: Nó com um filho
    if (raiz->esq == NULL) {
        No *temp = raiz->dir;
        free(raiz);
        return temp;
    } else if (raiz->dir == NULL) {
        No *temp = raiz->esq;
        free(raiz);
        return temp;
    }

    // Caso 3: Nó com dois filhos
    No *sucessor = raiz->dir;
    while (sucessor->esq != NULL) {
        sucessor = sucessor->esq;
    }
    raiz->valor = sucessor->valor; // Copia o valor do sucessor
    free(sucessor);
    raiz->dir = RemoveRaiz(raiz->dir); // Remove o sucessor

    return raiz;
}






GRAFOS:
    É uma estrutura genérica
        n vértices
        m arestas
    Exemplo:
        1 - 2
        |   |
        3 - 4

    jeito mais simples é assumir que o numero de vertices é fixo e usar uma matriz de adjacência (f x f) para representar as arestas.

    1 2 3 4
 1   0 1 1 0
 2   1 0 1 0
 3   1 1 0 1
 4   0 0 1 0 

    OU usar uma lista encadeada de adjacência, onde cada vértice tem uma lista encadeada onde
    estão listados seus vizinhos.    
*/