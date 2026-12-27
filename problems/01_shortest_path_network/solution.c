#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define INF (LLONG_MAX / 4)

typedef struct {
    int to;
    long long weight;
    int next;
} Edge;

typedef struct {
    long long dist;
    int node;
} HeapNode;

typedef struct {
    HeapNode *data;
    size_t size;
    size_t capacity;
} MinHeap;

static void heap_init(MinHeap *h, size_t initial_cap) {
    h->data = (HeapNode *)malloc(initial_cap * sizeof(HeapNode));
    h->size = 0;
    h->capacity = initial_cap;
}

static void heap_free(MinHeap *h) {
    free(h->data);
    h->data = NULL;
    h->size = 0;
    h->capacity = 0;
}

static void heap_push(MinHeap *h, long long dist, int node) {
    if (h->size == h->capacity) {
        h->capacity *= 2;
        HeapNode *tmp = (HeapNode *)realloc(h->data, h->capacity * sizeof(HeapNode));
        if (!tmp) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
        h->data = tmp;
    }
    size_t i = h->size++;
    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (h->data[parent].dist <= dist) {
            break;
        }
        h->data[i] = h->data[parent];
        i = parent;
    }
    h->data[i].dist = dist;
    h->data[i].node = node;
}

static HeapNode heap_pop(MinHeap *h) {
    HeapNode root = h->data[0];
    HeapNode last = h->data[--h->size];
    size_t i = 0;
    while (2 * i + 1 < h->size) {
        size_t left = 2 * i + 1;
        size_t right = left + 1;
        size_t smallest = left;
        if (right < h->size && h->data[right].dist < h->data[left].dist) {
            smallest = right;
        }
        if (last.dist <= h->data[smallest].dist) {
            break;
        }
        h->data[i] = h->data[smallest];
        i = smallest;
    }
    if (h->size > 0) {
        h->data[i] = last;
    }
    return root;
}

int main(void) {
    int n, m, s, t;
    if (scanf("%d %d %d %d", &n, &m, &s, &t) != 4) {
        return 0;
    }

    int *head = (int *)malloc((size_t)(n + 1) * sizeof(int));
    long long *dist = (long long *)malloc((size_t)(n + 1) * sizeof(long long));
    Edge *edges = (Edge *)malloc((size_t)(m > 0 ? m : 1) * sizeof(Edge));

    if (!head || !dist || !edges) {
        fprintf(stderr, "Memory allocation failed\n");
        free(head);
        free(dist);
        free(edges);
        return EXIT_FAILURE;
    }

    for (int i = 1; i <= n; ++i) {
        head[i] = -1;
        dist[i] = INF;
    }

    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        if (scanf("%d %d %lld", &u, &v, &w) != 3) {
            break;
        }
        edges[i].to = v;
        edges[i].weight = w;
        edges[i].next = head[u];
        head[u] = i;
    }

    MinHeap pq;
    heap_init(&pq, (size_t)(m + n + 16));
    dist[s] = 0;
    heap_push(&pq, 0, s);

    while (pq.size > 0) {
        HeapNode cur = heap_pop(&pq);
        if (cur.dist > dist[cur.node]) {
            continue;
        }
        if (cur.node == t) {
            break;
        }
        for (int e = head[cur.node]; e != -1; e = edges[e].next) {
            int nxt = edges[e].to;
            long long nd = cur.dist + edges[e].weight;
            if (nd < dist[nxt]) {
                dist[nxt] = nd;
                heap_push(&pq, nd, nxt);
            }
        }
    }

    if (dist[t] >= INF) {
        printf("-1\n");
    } else {
        printf("%lld\n", dist[t]);
    }

    heap_free(&pq);
    free(head);
    free(dist);
    free(edges);
    return 0;
}
