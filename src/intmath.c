/*!
 * \file intmath.c
 * \brief Math utilities for integral types, including division and modulo
 *
 * \version 0.1
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-08-10
 * \copyright Copyright (c) 2026
 */

// clang-format Language: C

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include "intmath.h"
#include <stdlib.h>
#include <assert.h>
#include <math.h>

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

// none

/* ========================================================================== */
/*                             Static Locals                                  */
/* ========================================================================== */

// none

/* ========================================================================== */
/*                                Externs                                     */
/* ========================================================================== */

// none

/* ========================================================================== */
/*                              Enumerations                                  */
/* ========================================================================== */

// none

/* ========================================================================== */
/*                         Structure Definitions                              */
/* ========================================================================== */

// none

/* ========================================================================== */
/*                       Static Function Definitions                          */
/* ========================================================================== */

// none

/* ========================================================================== */
/*                          Function Definitions                              */
/* ========================================================================== */

#define INTPOW_DEFINE(suf, T) \
T intpow##suf(T base, uint8_t exp) { \
    T result = 1; \
    for (uint8_t i = 0; i < exp; i++) { \
        result *= base; \
    } \
    return result; \
} 

    STDINT_TYPE_MAP(INTPOW_DEFINE) // Define intpow functions

#undef INTPOW_DEFINE

struct i8div_t i8div(i8 num, i8 den) {
    assert(den != 0 && "Cannot divide by zero!");
    return (struct i8div_t) {num / den, num % den};
}

struct i16div_t i16div(i16 num, i16 den) {
    assert(den != 0 && "Cannot divide by zero!");
    return (struct i16div_t) {num / den, num % den};
}

struct i32div_t i32div(i32 num, i32 den) {
    assert(den != 0 && "Cannot divide by zero!");
    return (struct i32div_t) {num / den, num % den};
}

struct i64div_t i64div(i64 num, i64 den) {
    assert(den != 0 && "Cannot divide by zero!");
    return (struct i64div_t) {num / den, num % den};
}

struct u8div_t u8div(u8 num, u8 den) {
    assert(den != 0 && "Cannot divide by zero!");
    return (struct u8div_t) {num / den, num % den};
}

struct u16div_t u16div(u16 num, u16 den) {
    assert(den != 0 && "Cannot divide by zero!");
    return (struct u16div_t) {num / den, num % den};
}

struct u32div_t u32div(u32 num, u32 den) {
    assert(den != 0 && "Cannot divide by zero!");
    return (struct u32div_t) {num / den, num % den};
}

struct u64div_t u64div(u64 num, u64 den) {
    assert(den != 0 && "Cannot divide by zero!");
    return (struct u64div_t) {num / den, num % den};
}

enum RootCounts quadraticSolve(double a, double b, double c, double *r1, double *r2) {
    if (a == 0) { // degenerate case, no dividing by zero
        if (b == 0) { // c == 0 has no dependency on x
            return (c == 0) ? ROOTS_INFINITE : ROOTS_NONE;
        }

        double x = -c/b; // it's just a line
        if (r1) *r1 = x;
        return ROOTS_1;
    }

    double M = pow(b,2) - 4*a*c;
    if (M < 0) {
        return ROOTS_NONE;
    } else { // both remaining cases have at least this root
        double x1 = (-b - sqrt(M))/ (2*a);
        if (r1) *r1 = x1;

        if (M > 0) { // second root needed in this case
            double x2 = (-b + sqrt(M)) / (2*a);
            if (r2) *r2 = x2;
            return ROOTS_2;
        }

        return ROOTS_1;
    }
}

int GCD(int a, int b) {
    a = abs(a);
    b = abs(b);

    assert((a != 0 || b != 0) && "GCD(0,0) is undefined");

    if (a < b) {
        int temp = a;
        a = b;
        b = temp;
    }

    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

#undef INTPOW_DEFINE