
void GRAPHdijkstra(Graph G, int w[100][100], vertex s){

    int dist[G->V];
    bool visited[G->V];

    // Inicializacao
    for(vertex v = 0; v < G->V; v++){
        dist[v] = INT_MAX;
        visited[v] = false;
    }

    dist[s] = 0;

    // Dijkstra
    for(vertex i = 0; i < G->V; i++){

        vertex v = -1;

        // Escolhe o vertice de menor distancia
        for(vertex u = 0; u < G->V; u++){
            if(!visited[u] && (v == -1 || dist[u] < dist[v]))
                v = u;
        }

        if(v == -1 || dist[v] == INT_MAX)
            break;

        visited[v] = true;

        // Relaxamento
        for(vertex u = 0; u < G->V; u++){

            if(G->adj[v][u] && !visited[u] &&
               dist[v] + w[v][u] < dist[u]){

                dist[u] = dist[v] + w[v][u];
            }
        }
    }

    // Resultados
    for(vertex v = 0; v < G->V; v++){
        if(dist[v] == INT_MAX)
            printf("%d: infinito\n", v);
        else
            printf("%d: %d\n", v, dist[v]);
    }
}
