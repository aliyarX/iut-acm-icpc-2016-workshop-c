#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) {
        return 0;
    }

    long long *row = (long long *)calloc((size_t)n, sizeof(long long));
    if (!row) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; ++i) {
        row[i] = 1;
        for (int j = i - 1; j >= 1; --j) {
            row[j] += row[j - 1];
        }

        for (int j = 0; j <= i; ++j) {
            if (j > 0) {
                putchar(' ');
            }
            printf("%lld", row[j]);
        }
        putchar('\n');
    }

    free(row);
    return 0;
}
