#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "pi.h"

#ifndef _TIMER_H_
#define _TIMER_H_
#include <sys/time.h>

/* Same timing macro used in sort.c */
#define GET_TIME(now) { \
    struct timeval t; \
    gettimeofday(&t, NULL); \
    now = t.tv_sec + t.tv_usec / 1000000.0; \
}
#endif

/**
 * @brief Program entry point
 *
 * Usage:
 *   ./pi <n>
 *
 * Where n is the number of terms in the Leibniz series
 */
int main(int argc, char **argv)
{
    if (argc != 2) {
        printf("Usage: %s <n>\n", argv[0]);
        printf("  n must be a positive integer\n");
        return EXIT_FAILURE;
    }

    long long n = atoll(argv[1]);

    if (n <= 0) {
        printf("Error: n must be greater than 0\n");
        return 1;
    }

    double start, end;
    double pi_estimate;
    const double pi_actual = acos(-1);

    /* Time only the summation loop */
    GET_TIME(start);
    pi_estimate = estimate_pi(n);
    GET_TIME(end);

    double elapsed = end - start;

    printf("Number of terms (n): %lld\n", n);
    printf("Estimated pi value : %.15f\n", pi_estimate);
    printf("Actual pi value    : %.15f\n", pi_actual);
    printf("Elapsed time       : %lf seconds\n", elapsed);

    return 0;
}
