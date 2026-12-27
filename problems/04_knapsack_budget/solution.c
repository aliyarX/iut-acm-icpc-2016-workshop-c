#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, capacity;
    if (scanf("%d %d", &n, &capacity) != 2) {
        return 0;
    }

    long long *dp = (long long *)calloc((size_t)(capacity + 1), sizeof(long long));
    if (!dp) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; ++i) {
        int w;
        long long v;
        if (scanf("%d %lld", &w, &v) != 2) {
            break;
        }
        if (w > capacity) {
            continue;
        }
        for (int c = capacity; c >= w; --c) {
            long long candidate = dp[c - w] + v;
            if (candidate > dp[c]) {
                dp[c] = candidate;
            }
        }
    }

    printf("%lld\n", dp[capacity]);
    free(dp);
    return 0;
}
