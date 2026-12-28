/*!
 * \file maclaurin.c
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Implementation for Maclaurin series approximations
 * They have no dependencies whatsoever on <math.h> internally. 
 *
 * \version 0.1
 * \date 2026-12-16
 * 
 * \copyright Copyright (c) 2026
 */

#include "maclaurin.h"
#include <assert.h>
#include <float.h>

/*! Number of terms in each sum to consider */
#define MCL_TERMS 7

// just need the magic constant, not all of <math.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static_assert(MCL_TERMS >= 1, "Must have at least one term in approximation");

static inline double mcl_abs(double x) {
    return (x > 0) ? x : -x;
}

double mcl_factorial(unsigned short n) {
    assert(n < MAX_FACT_IDX && "Only a fixed number of factorials may be cached.");

    static double facts[MAX_FACT_IDX] = {1.0}; // initialize cache[0]
    static unsigned short ulim = 0; // highest index for which value known

    if (n > ulim) {
        for (unsigned short i = ulim + 1; i <= n; i++) {
            facts[i] = facts[i-1] * i;
        }
        ulim = n;
    } 
    return facts[n];
}

double mcl_exp(double x) {
    double term = 1.0;
    double sum = term;
    for (int n = 1; n < MCL_TERMS; n++) {
        term *= x / n;
        sum += term;
    }
    return sum;
}

double mcl_log(double x) {
    assert((x > 0 && x <= 2) && "The ln(x) series centered at 1 converges for 0 < x <= 2");

    const double z = x - 1;
    double term = z;
    double sum = term;

    for (int n = 2; n <= MCL_TERMS; n++) {
        term *= -z;
        sum += term / n;
    }
    return sum;
}

double mcl_sin(double x) {
    double term = x;
    double sum = term;
    const double xsq = x * x;

    for (int n = 1; n < MCL_TERMS; n++) { // recurrence relation avoids repeat computation
        term *= -xsq / ((2.0 * n) * (2.0 * n + 1));
        sum += term;
    }
    return sum;
}

double mcl_cos(double x) {
    double term = 1.0;
    double sum = term;
    const double xsq = x * x;

    for (int n = 1; n < MCL_TERMS; n++) {
        term *= -xsq / ((2.0 * n - 1) * (2.0 * n));
        sum += term;
    }
    return sum;
}

double mcl_tan(double x) {
    double c = mcl_cos(x);
    assert(mcl_abs(c) > 10 * DBL_EPSILON && "No division by zero!");
    return mcl_sin(x) / c;
}

double mcl_asin(double x) {
    assert(x >= -1.0 && x <= 1.0 && "The series converges only on a finite interval.");

    double term = x;
    double sum = term;
    const double xsq = x * x;

    for (int n = 0; n < MCL_TERMS - 1; n++) {
        term *= ((2.0 * n + 1) * (2.0 * n + 1)) 
              / ((2.0 * n + 2) * (2.0 * n + 3)) * xsq;
        sum += term;
    }
    return sum;
}

double mcl_acos(double x) {
    return M_PI / 2.0 - mcl_asin(x);
}

double mcl_atan(double x) {
    assert(x >= -1.0 && x <= 1.0 && "The series converges only on a finite interval.");

    double term = x;
    double sum = term;
    const double xsq = x * x;

    for (int n = 1; n < MCL_TERMS; n++) {
        term *= -xsq;
        sum += term / (2.0 * n + 1);
    }
    return sum;
}

double mcl_sinh(double x) {
    double term = x;
    double sum = term;
    const double xsq = x * x;

    for (int n = 1; n < MCL_TERMS; n++) {
        term *= xsq / ((2.0 * n) * (2.0 * n + 1)); // no negation
        sum += term;
    }
    return sum;
}

double mcl_cosh(double x) {
    double term = 1.0;
    double sum = term;
    const double xsq = x * x;

    for (int n = 1; n < MCL_TERMS; n++) {
        term *= xsq / ((2.0 * n - 1) * (2.0 * n)); // no negation
        sum += term;
    }
    return sum;
}

double mcl_tanh(double x) {
    return mcl_sinh(x) / mcl_cosh(x); // never divides by zero
}

double mcl_asinh(double x) {
    assert(x >= -1.0 && x <= 1.0 && "The series converges only on a finite interval.");

    double term = x;
    double sum = term;
    const double xsq = x * x;

    for (int n = 0; n < MCL_TERMS - 1; n++) {
        term *= ((2.0 * n + 1) * (2.0 * n + 1)) // negate alternating sign
              / ((2.0 * n + 2) * (2.0 * n + 3)) * -xsq;
        sum += term;
    }
    return sum;
}

double mcl_atanh(double x) {
    assert(x > -1.0 && x < 1.0 && "The series converges only on a finite interval");
    double term = x;
    double sum = term;
    const double xsq = x * x;

    for (int n = 1; n < MCL_TERMS; n++) {
        term *= xsq; // no negation
        sum += term / (2.0 * n + 1);
    }
    return sum;
}