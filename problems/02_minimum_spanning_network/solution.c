#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int u;
    int v;
    long long w;
} Edge;

static int cmp_edge(const void *a, const void *b) {
    const Edge *ea = (const Edge *)a;
    const Edge *eb = (const Edge *)b;
    return (ea->w > eb->w) - (ea->w < eb->w);
}

static int find_set(int *parent, int x) {
    if (parent[x] != x) {
        parent[x] = find_set(parent, parent[x]);
    }
    return parent[x];
}

static int union_sets(int *parent, int *rank_arr, int a, int b) {
    int ra = find_set(parent, a);
    int rb = find_set(parent, b);
    if (ra == rb) {
        return 0;
    }
    if (rank_arr[ra] < rank_arr[rb]) {
        parent[ra] = rb;
    } else if (rank_arr[ra] > rank_arr[rb]) {
        parent[rb] = ra;
    } else {
        parent[rb] = ra;
        rank_arr[ra]++;
    }
    return 1;
}

int main(void) {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) {
        return 0;
    }

    Edge *edges = (Edge *)malloc((size_t)(m > 0 ? m : 1) * sizeof(Edge));
    int *parent = (int *)malloc((size_t)(n + 1) * sizeof(int));
    int *rank_arr = (int *)calloc((size_t)(n + 1), sizeof(int));

    if (!edges || !parent || !rank_arr) {
        fprintf(stderr, "Memory allocation failed\n");
        free(edges);
        free(parent);
        free(rank_arr);
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= n; ++i) {
        parent[i] = i;
    }

    for (int i = 0; i < m; ++i) {
        if (scanf("%d %d %lld", &edges[i].u, &edges[i].v, &edges[i].w) != 3) {
            break;
        }
    }

    qsort(edges, (size_t)m, sizeof(Edge), cmp_edge);

    long long total_cost = 0;
    int edges_used = 0;

    for (int i = 0; i < m && edges_used < n - 1; ++i) {
        if (union_sets(parent, rank_arr, edges[i].u, edges[i].v)) {
            total_cost += edges[i].w;
            edges_used++;
        }
    }

    if (edges_used == n - 1) {
        printf("%lld\n", total_cost);
    } else {
        printf("IMPOSSIBLE\n");
    }

    free(edges);
    free(parent);
    free(rank_arr);
    return 0;
}
