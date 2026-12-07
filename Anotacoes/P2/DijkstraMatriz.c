static void dijkstraInitialize(vertex count, int dist[], bool visited[]){
    for(vertex v = 0; v < count; v++){
        dist[v] = INT_MAX;
        visited[v] = false;
    }
}

static vertex dijkstraFindClosestUnvisited(vertex count, int dist[], bool visited[]){
    vertex closest = -1;

    for(vertex v = 0; v < count; v++){
        if(!visited[v] && (closest == -1 || dist[v] < dist[closest]))
            closest = v;
    }

    return closest;
}

static void dijkstraRelaxNeighbors(Graph G, int w[100][100], int dist[], bool visited[], vertex v){
    for(vertex u = 0; u < G->V; u++){
        if(G->adj[v][u] && !visited[u] &&
           dist[v] + w[v][u] < dist[u]){
            dist[u] = dist[v] + w[v][u];
        }
    }
}

static void dijkstraPrintDistances(vertex count, int dist[]){
    for(vertex v = 0; v < count; v++){
        if(dist[v] == INT_MAX)
            printf("%d: infinito\n", v);
        else
            printf("%d: %d\n", v, dist[v]);
    }
}

void GRAPHdijkstra(Graph G, int w[100][100], vertex s){
    int dist[G->V];
    bool visited[G->V];

    dijkstraInitialize(G->V, dist, visited);
    dist[s] = 0;

    for(vertex i = 0; i < G->V; i++){
        vertex v = dijkstraFindClosestUnvisited(G->V, dist, visited);

        if(v == -1 || dist[v] == INT_MAX)
            break;

        visited[v] = true;
        dijkstraRelaxNeighbors(G, w, dist, visited, v);
    }

    dijkstraPrintDistances(G->V, dist);
}
