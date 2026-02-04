#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "pi.h"
#include <sys/time.h>

/* Timing macro */
#define GET_TIME(now) {                 \
    struct timeval t;                  \
    gettimeofday(&t, NULL);             \
    now = t.tv_sec + t.tv_usec / 1e6;   \
}

/**
 * Usage:
 *   ./pi <n>
 *
 * Output (CSV, one line):
 *   n,run,time_seconds,pi_estimate
 */
int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <n>\n", argv[0]);
        return 1;
    }

    long long n = atoll(argv[1]);
    if (n <= 0) {
        fprintf(stderr, "Error: n must be > 0\n");
        return 1;
    }

    /* Get run number from environment (set by sbatch script) */
    int run = 0;
    char *run_env = getenv("RUN_ID");
    if (run_env != NULL) {
        run = atoi(run_env);
    }

    double start, end;
    double pi_estimate;

    GET_TIME(start);
    pi_estimate = estimate_pi(n);
    GET_TIME(end);

    double elapsed = end - start;

    /* CSV output only */
    printf("%lld,%d,%.9f,%.15f\n",
           n, run, elapsed, pi_estimate);

    return 0;
}
