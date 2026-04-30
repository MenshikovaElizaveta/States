#include "graph_distributor.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX

// n - количество городов
// m - количество дорог
// roads - таблица дорог (откуда, куда, длинна)
// k - количество столиц
// capitals - номера стольц

int* distributionofgraphnodes(int n, int m, int **roads, int k, int *capitals) {
    int **adj = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 0; i <= n; i++) {
        adj[i] = (int *)malloc((n + 1) * sizeof(int));
        for (int j = 0; j <= n; j++) adj[i][j] = INF;
    }

    for (int i = 0; i < m; i++) {
        int u = roads[i][0];
        int v = roads[i][1];
        int len = roads[i][2];
        if (u <= n && v <= n) {
            adj[u][v] = adj[v][u] = len;
        }
    }

    // owner - масив принадежности государствам

    int *owner = (int *)calloc(n + 1, sizeof(int)); 
    for (int i = 0; i < k; i++) {
        owner[capitals[i]] = i + 1;
    }

    int distributed_count = k; // городов распределили
    while (distributed_count < n) {

        // added_in_this_round - получилось ли за один перебор распределить хотябы один город
        
        bool added_in_this_round = false;

        for (int state = 1; state <= k; state++) {
            if (distributed_count >= n) break;

            int min_dist = INF; // хроним кротчайшую дроргу в момент перебора
            int best_city = -1; // хроним ближайший город в момент перебора

            for (int i = 1; i <= n; i++) {
                if (owner[i] == state) {
                    for (int j = 1; j <= n; j++) {
                        if (owner[j] == 0 && adj[i][j] < min_dist) {
                            min_dist = adj[i][j];
                            best_city = j;
                        }
                    }
                }
            }

            if (best_city != -1) {
                owner[best_city] = state;
                distributed_count++;
                added_in_this_round = true;
            }
        }

        if (!added_in_this_round) break; 
    }

    for (int i = 0; i <= n; i++) free(adj[i]);
    free(adj);

    return owner;
}
