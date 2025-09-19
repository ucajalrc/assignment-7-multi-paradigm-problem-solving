/*
  stats.c — Procedural implementation in C
  Calculates mean, median, and mode(s) for a list of integers.

  Compile:
      cc -std=c11 -O2 -Wall -Wextra -o stats stats.c

  Run:
      ./stats 1 2 2 3 5 5 5 8
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>  // <-- needed for INT_MIN / INT_MAX

/* qsort comparator for ints */
static int cmp_ints(const void *a, const void *b) {
    int ia = *(const int*)a, ib = *(const int*)b;
    return (ia > ib) - (ia < ib);
}

/* mean as double for precision */
static double mean(const int *a, size_t n) {
    long long sum = 0;
    for (size_t i = 0; i < n; ++i) sum += a[i];
    return (double)sum / (double)n;
}

/* median using sorted array */
static double median_sorted(const int *sorted, size_t n) {
    if (n % 2 == 1) {
        return (double)sorted[n/2];
    } else {
        long long s = (long long)sorted[n/2 - 1] + (long long)sorted[n/2];
        return (double)s / 2.0;
    }
}

/* modes from sorted array; returns malloc'ed list and writes out_count */
static int* modes_sorted(const int *sorted, size_t n, size_t *out_count) {
    if (n == 0) { *out_count = 0; return NULL; }

    size_t best = 1, cur = 1;
    for (size_t i = 1; i < n; ++i) {
        if (sorted[i] == sorted[i-1]) cur++;
        else { if (cur > best) best = cur; cur = 1; }
    }
    if (cur > best) best = cur;

    int *m = (int*)malloc(n * sizeof(int));
    if (!m) { perror("malloc"); exit(1); }

    size_t mcount = 0; cur = 1;
    for (size_t i = 1; i <= n; ++i) {
        if (i < n && sorted[i] == sorted[i-1]) cur++;
        else {
            if (cur == best) m[mcount++] = sorted[i-1];
            cur = 1;
        }
    }

    int *res = (int*)realloc(m, mcount * sizeof(int));
    if (!res && mcount > 0) res = m;
    *out_count = mcount;
    return res;
}

/* parse argv integers into array. returns malloc'ed array & count */
static int* parse_args_to_ints(int argc, char **argv, size_t *out_n) {
    if (argc <= 1) {
        fprintf(stderr, "usage: %s <int1> <int2> ...\n", argv[0]);
        exit(2);
    }
    size_t n = (size_t)(argc - 1);
    int *a = (int*)malloc(n * sizeof(int));
    if (!a) { perror("malloc"); exit(1); }

    for (int i = 1; i < argc; ++i) {
        char *end = NULL;
        errno = 0;
        long v = strtol(argv[i], &end, 10);
        if (errno != 0 || end == argv[i] || *end != '\0' || v < INT_MIN || v > INT_MAX) {
            fprintf(stderr, "invalid integer: '%s'\n", argv[i]);
            free(a);
            exit(2);
        }
        a[i-1] = (int)v;
    }
    *out_n = n;
    return a;
}

int main(int argc, char **argv) {
    size_t n = 0;
    int *a = parse_args_to_ints(argc, argv, &n);

    int *sorted = (int*)malloc(n * sizeof(int));
    if (!sorted) { perror("malloc"); free(a); return 1; }
    for (size_t i = 0; i < n; ++i) sorted[i] = a[i];
    qsort(sorted, n, sizeof(int), cmp_ints);

    double m_mean = mean(a, n);
    double m_med  = median_sorted(sorted, n);

    size_t modes_count = 0;
    int *modes = modes_sorted(sorted, n, &modes_count);

    printf("count: %zu\n", n);
    printf("mean : %.6f\n", m_mean);
    printf("median: %.6f\n", m_med);
    printf("mode(s) [%zu]: ", modes_count);
    for (size_t i = 0; i < modes_count; ++i) {
        printf("%d%s", modes[i], (i + 1 < modes_count) ? " " : "");
    }
    printf("\n");

    free(modes);
    free(sorted);
    free(a);
    return 0;
}
