#include <stdio.h>
#include <stdlib.h>

#define MAX 101 // +1 pentru a folosi noduri de la 1 la 100
#define INF 999999

typedef struct {
    int u, v, cost;
} Edge;

Edge edges[500]; // Marim capacitatea pentru siguranta
int nEdges = 0, nNodes = 0;

void readCSV(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Eroare: Nu s-a putut deschide %s\n", filename);
        return;
    }
    nEdges = 0; nNodes = 0;
    char line[100];
    fgets(line, sizeof(line), f); // Ignora header-ul

    while (fscanf(f, "%d,%d,%d", &edges[nEdges].u, &edges[nEdges].v, &edges[nEdges].cost) == 3) {
        if (edges[nEdges].u > nNodes) nNodes = edges[nEdges].u;
        if (edges[nEdges].v > nNodes) nNodes = edges[nEdges].v;
        nEdges++;
    }
    fclose(f);
}

void printPath(int prev[], int endNode) {
    if (prev[endNode] == -1 && endNode != 1) { // 1 e startul implicit
        printf("Nu exista drum.");
        return;
    }
    int path[MAX], pIdx = 0;
    int curr = endNode;

    while (curr != -1 && pIdx < MAX) {
        path[pIdx++] = curr;
        curr = prev[curr];
    }

    for (int i = pIdx - 1; i >= 0; i--) {
        printf("%d%s", path[i], (i == 0 ? "" : " -> "));
    }
    printf("\n");
}

void dijkstra(int start) {
    int dist[MAX], prev[MAX], visited[MAX];
    for (int i = 0; i <= nNodes; i++) {
        dist[i] = INF; visited[i] = 0; prev[i] = -1;
    }
    dist[start] = 0;

    for (int i = 0; i < nNodes; i++) {
        int u = -1, min = INF;
        for (int j = 1; j <= nNodes; j++)
            if (!visited[j] && dist[j] < min) { min = dist[j]; u = j; }

        if (u == -1) break;
        visited[u] = 1;

        for (int e = 0; e < nEdges; e++) {
            if (edges[e].u == u) {
                int v = edges[e].v;
                if (dist[u] + edges[e].cost < dist[v]) {
                    dist[v] = dist[u] + edges[e].cost;
                    prev[v] = u;
                }
            }
        }
    }
    printf("\n--- DIJKSTRA ---\nCost total: %d\nDrum: ", dist[nNodes]);
    printPath(prev, nNodes);
}

void bellmanFord(int start) {
    int dist[MAX], prev[MAX];
    for (int i = 0; i <= nNodes; i++) {
        dist[i] = INF; prev[i] = -1;
    }
    dist[start] = 0;

    for (int i = 1; i <= nNodes - 1; i++) {
        for (int j = 0; j < nEdges; j++) {
            int u = edges[j].u, v = edges[j].v, w = edges[j].cost;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
            }
        }
    }
    printf("\n--- BELLMAN-FORD ---\nCost total: %d\nDrum: ", dist[nNodes]);
    printPath(prev, nNodes);
}

int main() {
    readCSV("graf.csv");
    if (nNodes > 0) {
        dijkstra(1);
        bellmanFord(1);
    }
    return 0;
}