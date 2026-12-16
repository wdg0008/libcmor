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

// none

/* ========================================================================== */
/*                         Structure Declarations                             */
/* ========================================================================== */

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