#include "pi.h"

/**
 * @brief Estimate pi using the Leibniz series:
 *        pi ≈ 4 * Σ (-1)^k / (2k + 1)
 *
 * @param n Number of terms to compute
 * @return Approximate value of pi
 */
double estimate_pi(long long n)
{
    double sum = 0.0;

    for (long long k = 0; k < n; k++) {
        double term = (k % 2 == 0 ? 1.0 : -1.0) / (2.0 * k + 1.0);
        sum += term;
    }

    return 4.0 * sum;
}
