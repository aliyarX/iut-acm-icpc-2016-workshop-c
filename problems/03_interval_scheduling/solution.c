#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long start;
    long long end;
} Interval;

static int cmp_interval(const void *a, const void *b) {
    const Interval *ia = (const Interval *)a;
    const Interval *ib = (const Interval *)b;
    if (ia->end != ib->end) {
        return (ia->end > ib->end) - (ia->end < ib->end);
    }
    return (ia->start > ib->start) - (ia->start < ib->start);
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("0\n");
        return 0;
    }

    Interval *intervals = (Interval *)malloc((size_t)n * sizeof(Interval));
    if (!intervals) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; ++i) {
        if (scanf("%lld %lld", &intervals[i].start, &intervals[i].end) != 2) {
            break;
        }
    }

    qsort(intervals, (size_t)n, sizeof(Interval), cmp_interval);

    int count = 0;
    long long last_end = LLONG_MIN;

    for (int i = 0; i < n; ++i) {
        if (intervals[i].start >= last_end) {
            count++;
            last_end = intervals[i].end;
        }
    }

    printf("%d\n", count);
    free(intervals);
    return 0;
}
