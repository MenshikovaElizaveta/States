#include <stdio.h>
#include <stdlib.h>
#include "graph_distributor.h"

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 1;

    int **roads = (int **)malloc(m * sizeof(int *));
    for (int i = 0; i < m; i++) {
        roads[i] = (int *)malloc(3 * sizeof(int));
        scanf("%d %d %d", &roads[i][0], &roads[i][1], &roads[i][2]);
    }

    int k;
    scanf("%d", &k);
    int *capitals = (int *)malloc(k * sizeof(int));
    for (int i = 0; i < k; i++) {
        scanf("%d", &capitals[i]);
    }

    int *owner = distributionofgraphnodes(n, m, roads, k, capitals);

    for (int state = 1; state <= k; state++) {
        printf("State %d cities:", state);
        for (int i = 1; i <= n; i++) {
            if (owner[i] == state) {
                printf(" %d", i);
            }
        }
        printf("\n");
    }

    for (int i = 0; i < m; i++) free(roads[i]);
    free(roads);
    free(capitals);
    free(owner);

    return 0;
}
