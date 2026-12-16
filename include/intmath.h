/*!
 * \file intmath.h
 * \brief Math utilities for integral types, including division and modulo
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-06-20
 * \copyright Copyright (c) 2026
 */

// clang-format Language: C

#ifndef INTMATH_H
#define INTMATH_H

/* ========================================================================== */
/*                             Include Files                                  */
/* ========================================================================== */

#include <stdint.h>
#include "metamacros.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

/*!
 * \brief Divide by a constant without using division instructions
 * \remark Uses compile-time constant folding to calculate multiplication of magic shift
 * \param[in] num     The number to divide, or the dividend
 * \param[in] divisor The number by which to divide, which should be a constant expression
 * \param[in] shift   The number of bits to shift by, which should be a constant expression
 * \warning divisor and shift should both be contant expressions to guarantee optimization!
 * \date 2026-06-20
 */
#define FAST_DIV_U16(num, divisor, shift) \
    ((uint16_t)( ((uint32_t)(num) * (((1ULL << (shift)) + (divisor) - 1ULL) / (divisor))) >> (shift) ))

/*!
 * \brief Divide by a constant without using division instructions
 * \remark Uses compile-time constant folding to calculate multiplication of magic shift
 * \param[in] num     The number to divide, or the dividend
 * \param[in] divisor The number by which to divide, which should be a constant expression
 * \param[in] shift   The number of bits to shift by, which should be a constant expression
 * \warning divisor and shift should both be contant expressions to guarantee optimization!
 * \date 2026-06-20
 */
#define FAST_DIV_U32(num, divisor, shift) \
    ((uint32_t)( ((uint64_t)(num) * (((1ULL << (shift)) + (divisor) - 1ULL) / (divisor))) >> (shift) ))

// lazy typedefs
typedef int8_t   Int8,   int8,   i8;
typedef uint8_t  UInt8,  uint8,  u8;
typedef int16_t  Int16,  int16,  i16;
typedef uint16_t UInt16, uint16, u16;
typedef int64_t  Int64,  int64,  i64;
typedef uint32_t UInt32, uint32, u32;
typedef int32_t  Int32,  int32,  i32;
typedef uint64_t UInt64, uint64, u64;

/* ========================================================================== */
/*                                Externs                                     */
/* ========================================================================== */

// none

/* ========================================================================== */
/*                              Enumerations                                  */
/* ========================================================================== */

/*! Enumerate number of solutions to an equation */
enum RootCounts {
    ROOTS_INFINITE = -1,
    ROOTS_NONE = 0,
    ROOTS_1 = 1,
    ROOTS_2 = 2
};

/* ========================================================================== */
/*                         Structure Declarations                             */
/* ========================================================================== */

/*! \brief Quotient and remainder struct for int8_t */
struct i8div_t { int8_t quot; int8_t rem; };

/*! \brief Quotient and remainder struct for int16_t */
struct i16div_t { int16_t quot; int16_t rem; };

/*! \brief Quotient and remainder struct for int32_t */
struct i32div_t { int32_t quot; int32_t rem; };

/*! \brief Quotient and remainder struct for int64_t */
struct i64div_t { int64_t quot; int64_t rem; };

/*! \brief Quotient and remainder struct for uint8_t */
struct u8div_t { uint8_t quot; uint8_t rem; };

/*! \brief Quotient and remainder struct for uint16_t */
struct u16div_t { uint16_t quot; uint16_t rem; };

/*! \brief Quotient and remainder struct for uint32_t */
struct u32div_t { uint32_t quot; uint32_t rem; };

/*! \brief Quotient and remainder struct for uint64_t */
struct u64div_t { uint64_t quot; uint64_t rem; };

/* ========================================================================== */
/*                  Internal/Private Structure Declarations                   */
/* ========================================================================== */

// none

/* ========================================================================== */
/*                       Static Function Definitions                          */
/* ========================================================================== */

// none

/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */

#define INTPOW_DECLARE(suf, T) \
T intpow##suf(T base, uint8_t exp); \

    STDINT_TYPE_MAP(INTPOW_DECLARE) // Declare intpow functions

#undef INTPOW_DECLARE

#define INTPOW_GENERIC(suf, T) T : intpow##suf

#define intpow(base, exp) _Generic((base), \
    STDINT_TYPE_MAP(INTPOW_GENERIC) \
)(base, exp)

struct i8div_t i8div(i8 num, i8 den);
struct i16div_t i16div(i16 num, i16 den);
struct i32div_t i32div(i32 num, i32 den);
struct i64div_t i64div(i64 num, i64 den);

#define idiv(num, den) _Generic((num), \
    i8: i8div, \
    i16: i16div, \
    i32: i32div, \
    i64: i64div \
)(num, den)

struct u8div_t u8div(u8 num, u8 den);
struct u16div_t u16div(u16 num, u16 den);
struct u32div_t u32div(u32 num, u32 den);
struct u64div_t u64div(u64 num, u64 den);

#define udiv(num, den) _Generic((num), \
    u8: u8div, \
    u16: u16div, \
    u32: u32div, \
    u64: u64div \
)(num, den)

/*!
 * \brief Solve a quadratic equation over real numbers
 * \remarks Assumes the form ax^2 + bx + c = 0
 * 
 * \param[in] a Coefficient of x^2
 * \param[in] b Coefficient of x
 * \param[in] c Constant term
 * \param[out] r1 First real root, if any 
 * \param[out] r2 Second real root, if any
 * \return RootCounts How many real roots the quadratic has 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
enum RootCounts quadraticSolve(double a, double b, double c, double* r1, double* r2);

/*!
 * \brief Computes the greatest common denominator of two integers
 * \remarks Uses the euclidean method to simplify computation 
 *
 * \param a 
 * \param b 
 * \return int 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
int GCD(int a, int b);

#ifdef __cplusplus
}
#endif

#endif // INTMATH_H