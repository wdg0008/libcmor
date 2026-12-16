/*!
 * \file maclaurin.c
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Implementation for Maclaurin series approximations
 * \version 0.1
 * \date 2026-12-16
 * 
 * \copyright Copyright (c) 2026
 */

#include "maclaurin.h"
#include <assert.h>

static inline int isOdd(int n) {
    return (n & 1);
}

double mcl_exp(double x) {
    double sum = 1;
    double term = 1;
    for (int n = 1; n <= N; n++) {
        term *= x / n;
        sum += term;
    }
    return sum;
}

double mcl_mercator(double x) {
    assert((x > 0 && x <= 2) && "The ln(x) series centered at 1 converges for 0 < x <= 2");
    const double z = x - 1;
    double sum = 0;
    double power = z;
    for (int n = 1; n <= N; n++) {
        sum += (isOdd(n) ? 1.0 : -1.0) * power / n;
        power *= z;
    }
    return sum;
}

double mcl_sin(double x) {
    double sum = 0;
    double term = x;
    for (int n = 0; n < N; n++) {
        sum += term;
        if (n + 1 < N) {
            term *= -(x * x) / ((2.0 * n + 2) * (2.0 * n + 3));
        }
    }
    return sum;
}

double mcl_cos(double x);

double mcl_tan(double x);

double mcl_asin(double x);

double mcl_acos(double x);

double mcl_atan(double x);

double mcl_sinh(double x);

double mcl_cosh(double x);

double mcl_asinh(double x);

double mcl_atanh(double x);