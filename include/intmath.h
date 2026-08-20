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

#ifdef __cplusplus
}
#endif

#endif // INTMATH_H