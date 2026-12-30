#ifndef INPUT_STATS_H
#define INPUT_STATS_H

#include <stdlib.h>

#define INPUT_STATS_MAX 10000

static int InputStatsCompare(const void* a, const void* b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}

static void InputStatsPrint(const char* name, int* samples, int n) {
    double sum = 0;
    int i;
    if (!n)
        return;
    for (i = 0; i < n; i++)
        sum += samples[i];
    qsort(samples, n, sizeof(*samples), InputStatsCompare);
    Com_Printf("  %-23s avg %7.1f  p95 %6d  p99 %6d  max %6d us (%d)\n", name, sum / n,
          samples[(95 * n - 1) / 100], samples[(99 * n - 1) / 100], samples[n - 1], n);
}

#endif
