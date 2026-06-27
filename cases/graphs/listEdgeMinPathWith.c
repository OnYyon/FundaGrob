#include <stdio.h>
#include <stdlib.h>

#define INF 1000000000

typedef struct {
    int from;
    int to;
    int weight;
} Edge;

void BellmanaFord(int n, int m, Edge edges[], int start, int dist[], int parent[]) {
    if (!dist || !parent) return;
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
    }
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
    }
    dist[start] = 0;

    for (int i = 0; i < n - 1; i++) {
        int changed = 0;
        for (int j = 0; j < m; j++) {
            int a = edges[j].from;
            int b = edges[j].to;
            int w = edges[j].weight;

            if (dist[a] != INF && dist[a] + w < dist[b]) {
                dist[b] = dist[a] + w;
                parent[b] = a;
                changed = 1;
            }
        }
        if (!changed) break;
    }
}

int buildPath(int start, int finish, int parent[], int path[]) {
    int len = 0;
    int current = finish;

    while (current != -1) {
        path[len++] = current;
        if (current == start) {
            break;
        }
        current = parent[current];
    }

    if (path[len - 1] != start) {
        return 0;
    }

    for (int i = 0; i < len / 2; i++) {
        int tmp = path[i];
        path[i] = path[len - 1 - i];
        path[len - 1 - i] = tmp;
    }

    return len;
}

void findMinPathClassic(int n, int m, Edge edges[], int S, int T, int u, int v) {
    int edge_weight = -1;
    for (int i = 0; i < m; i++) {
        if (edges[i].from == u && edges[i].to == v) {
            edge_weight = edges[i].weight;
            break;
        }
    }
    if (edge_weight == -1) {
        printf("Такого ребра нет в графе!\n");
        return;
    }

    int dist1[100], parent1[100];
    int dist2[100], parent2[100];

    BellmanaFord(n, m, edges, S, dist1, parent1);
    if (dist1[u] == INF) {
        printf("Путь невозможен: нельзя дойти от S до u\n");
        return;
    }

    BellmanaFord(n, m, edges, v, dist2, parent2);
    if (dist2[T] == INF) {
        printf("Путь невозможен: нельзя дойти от v до T\n");
        return;
    }

    int total_dist = dist1[u] + edge_weight + dist2[T];
    printf("%d", total_dist);
    int path1[100], path2[100];

    int len1 = buildPath(S, u, parent1, path1);
    int len2 = buildPath(v, T, parent2, path2);

    for (int i = 0; i < len1; i++) {
        printf("%d ", path1[i]);
    }
    for (int i = 0; i < len2; i++) {
        printf("%d ", path2[i]);
    }
    printf("\n");
}