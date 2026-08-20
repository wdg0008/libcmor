/*!
 * \file bittools.h
 * \brief Binary conversion tools and portability macros
 * \date 2026-06-10
 */

#ifndef BITTOOLS_H
#define BITTOOLS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ========================================================================== */
/*                           Macros & Typedefs                                */
/* ========================================================================== */

/*!
 * \defgroup masks
 * \brief Mask values for bits, nibbles, and bytes
 * \note Starts from least significant
 * 
 * \date 2026-06-11
 * \{
 */

#define BIT_00 (1u) /*!< mask for bit 0 */
#define BIT_01 (1u << 1) /*!< mask for bit 1 */
#define BIT_02 (1u << 2) /*!< mask for bit 2 */
#define BIT_03 (1u << 3) /*!< mask for bit 3 */
#define BIT_04 (1u << 4) /*!< mask for bit 4 */
#define BIT_05 (1u << 5) /*!< mask for bit 5 */
#define BIT_06 (1u << 6) /*!< mask for bit 6 */
#define BIT_07 (1u << 7) /*!< mask for bit 7 */

#define BIT_08 (1u << 8) /*!< mask for bit 8 */
#define BIT_09 (1u << 9) /*!< mask for bit 9 */
#define BIT_10 (1u << 10) /*!< mask for bit 10 */
#define BIT_11 (1u << 11) /*!< mask for bit 11 */
#define BIT_12 (1u << 12) /*!< mask for bit 12 */
#define BIT_13 (1u << 13) /*!< mask for bit 13 */
#define BIT_14 (1u << 14) /*!< mask for bit 14*/
#define BIT_15 (1u << 15) /*!< mask for bit 15 */

#define BIT_16 (1u << 16) /*!< mask for bit 16 */
#define BIT_17 (1u << 17) /*!< mask for bit 17 */
#define BIT_18 (1u << 18) /*!< mask for bit 18 */
#define BIT_19 (1u << 19) /*!< mask for bit 19 */
#define BIT_20 (1u << 20) /*!< mask for bit 20 */
#define BIT_21 (1u << 21) /*!< mask for bit 21 */
#define BIT_22 (1u << 22) /*!< mask for bit 22 */
#define BIT_23 (1u << 23) /*!< mask for bit 23 */

#define BIT_24 (1u << 24) /*!< mask for bit 24 */
#define BIT_25 (1u << 25) /*!< mask for bit 25 */
#define BIT_26 (1u << 26) /*!< mask for bit 26 */
#define BIT_27 (1u << 27) /*!< mask for bit 27 */
#define BIT_28 (1u << 28) /*!< mask for bit 28 */
#define BIT_29 (1u << 29) /*!< mask for bit 29 */
#define BIT_30 (1u << 30) /*!< mask for bit 30 */
#define BIT_31 (1u << 31) /*!< mask for bit 31 */

#define NIB_00 (0xFu) /*!< mask for nibble 0 */
#define NIB_01 (0xFu << 4) /*!< mask for nibble 1 */
#define NIB_02 (0xFu << 8) /*!< mask for nibble 2 */
#define NIB_03 (0xFu << 12) /*!< mask for nibble 3 */
#define NIB_04 (0xFu << 16) /*!< mask for nibble 4 */
#define NIB_05 (0xFu << 20) /*!< mask for nibble 5 */
#define NIB_06 (0xFu << 24) /*!< mask for nibble 6 */
#define NIB_07 (0xFu << 28) /*!< mask for nibble 7 */
#define NIB_08 (0xFu << 32) /*!< mask for nibble 8 */
#define NIB_09 (0xFu << 36) /*!< mask for nibble 9 */
#define NIB_10 (0xFu << 40) /*!< mask for nibble 10 */
#define NIB_11 (0xFu << 44) /*!< mask for nibble 11 */
#define NIB_12 (0xFu << 48) /*!< mask for nibble 12 */
#define NIB_13 (0xFu << 52) /*!< mask for nibble 13 */
#define NIB_14 (0xFu << 56) /*!< mask for nibble 14 */
#define NIB_15 (0xFu << 60) /*!< mask for nibble 15 */

#define BYTE_0 (0xFFu) /*!< mask for byte 0 */
#define BYTE_1 (0xFFu << 8) /*!< mask for byte 1 */
#define BYTE_2 (0xFFu << 16) /*!< mask for byte 2 */
#define BYTE_3 (0xFFu << 24) /*!< mask for byte 3 */
#define BYTE_4 (0xFFu << 32) /*!< mask for byte 4 */
#define BYTE_5 (0xFFu << 40) /*!< mask for byte 5 */
#define BYTE_6 (0xFFu << 48) /*!< mask for byte 6 */
#define BYTE_7 (0xFFu << 56) /*!< mask for byte 7 */

/*! \} */ // end of masks

/* ========================================================================== */
/*                                Externs                                     */
/* ========================================================================== */

//! lookup table to reverse the bits in any given byte
extern const uint8_t BitReverseTable256[256];

/* ========================================================================== */
/*                         Structure Declarations                             */
/* ========================================================================== */

/*!
 * \defgroup regtypes
 * \brief Type definitions for register structures
 * \date 2026-06-11
 * \{
 */

/*! \brief Bit filed representing an 8-bit register */
typedef struct bits8_t_ {
    uint64_t b00 : 1; uint64_t b01 : 1; uint64_t b02 : 1; uint64_t b03 : 1;
    uint64_t b04 : 1; uint64_t b05 : 1; uint64_t b06 : 1; uint64_t b07 : 1;
} bits8_t;

/*! \brief Bit filed representing a 16-bit register */
typedef struct bits16_t_ {
    uint64_t b00 : 1; uint64_t b01 : 1; uint64_t b02 : 1; uint64_t b03 : 1;
    uint64_t b04 : 1; uint64_t b05 : 1; uint64_t b06 : 1; uint64_t b07 : 1;
    uint64_t b08 : 1; uint64_t b09 : 1; uint64_t b10 : 1; uint64_t b11 : 1;
    uint64_t b12 : 1; uint64_t b13 : 1; uint64_t b14 : 1; uint64_t b15 : 1;
} bits16_t;

/*! \brief Bit filed representing a 32-bit register */
typedef struct bits32_t_ {
    uint64_t b00 : 1; uint64_t b01 : 1; uint64_t b02 : 1; uint64_t b03 : 1;
    uint64_t b04 : 1; uint64_t b05 : 1; uint64_t b06 : 1; uint64_t b07 : 1;
    uint64_t b08 : 1; uint64_t b09 : 1; uint64_t b10 : 1; uint64_t b11 : 1;
    uint64_t b12 : 1; uint64_t b13 : 1; uint64_t b14 : 1; uint64_t b15 : 1;
    uint64_t b16 : 1; uint64_t b17 : 1; uint64_t b18 : 1; uint64_t b19 : 1;
    uint64_t b20 : 1; uint64_t b21 : 1; uint64_t b22 : 1; uint64_t b23 : 1;
    uint64_t b24 : 1; uint64_t b25 : 1; uint64_t b26 : 1; uint64_t b27 : 1;
    uint64_t b28 : 1; uint64_t b29 : 1; uint64_t b30 : 1; uint64_t b31 : 1;
} bits32_t;

/*! \brief Bit filed representing a 64-bit register */
typedef struct bits64_t_ {
    uint64_t b00 : 1; uint64_t b01 : 1; uint64_t b02 : 1; uint64_t b03 : 1;
    uint64_t b04 : 1; uint64_t b05 : 1; uint64_t b06 : 1; uint64_t b07 : 1;
    uint64_t b08 : 1; uint64_t b09 : 1; uint64_t b10 : 1; uint64_t b11 : 1;
    uint64_t b12 : 1; uint64_t b13 : 1; uint64_t b14 : 1; uint64_t b15 : 1;
    uint64_t b16 : 1; uint64_t b17 : 1; uint64_t b18 : 1; uint64_t b19 : 1;
    uint64_t b20 : 1; uint64_t b21 : 1; uint64_t b22 : 1; uint64_t b23 : 1;
    uint64_t b24 : 1; uint64_t b25 : 1; uint64_t b26 : 1; uint64_t b27 : 1;
    uint64_t b28 : 1; uint64_t b29 : 1; uint64_t b30 : 1; uint64_t b31 : 1;
    uint64_t b32 : 1; uint64_t b33 : 1; uint64_t b34 : 1; uint64_t b35 : 1;
    uint64_t b36 : 1; uint64_t b37 : 1; uint64_t b38 : 1; uint64_t b39 : 1;
    uint64_t b40 : 1; uint64_t b41 : 1; uint64_t b42 : 1; uint64_t b43 : 1;
    uint64_t b44 : 1; uint64_t b45 : 1; uint64_t b46 : 1; uint64_t b47 : 1;
    uint64_t b48 : 1; uint64_t b49 : 1; uint64_t b50 : 1; uint64_t b51 : 1;
    uint64_t b52 : 1; uint64_t b53 : 1; uint64_t b54 : 1; uint64_t b55 : 1;
    uint64_t b56 : 1; uint64_t b57 : 1; uint64_t b58 : 1; uint64_t b59 : 1;
    uint64_t b60 : 1; uint64_t b61 : 1; uint64_t b62 : 1; uint64_t b63 : 1;
} bits64_t;

/*!
 * \brief Type representing an 8-bit register
 * \date 2026-07-17
 */
typedef union reg8_t_ {
    uint8_t u8;   //!< unsigned byte
    int8_t i8;    //!< signed byte
    bits8_t bits; //!< bitwise representation
} reg8_t;

/*!
 * \brief Type representing a 16-bit register
 * \date 2026-07-17
 */
typedef union reg16_t_ {
    uint16_t u16;   //!< unsigned
    int16_t i16;    //!< signed
    reg8_t reg8[2]; //!< 8-bit registers
    bits16_t bits;  //!< bitwise representation
} reg16_t;

/*
    reg32_t r32;
    r32.i32 = -1;
    r32.reg16[1].reg8[1].bits.b03 = 0;
    r32.reg16[0].i16 = 34;
*/

/*!
 * \brief Type representing a 32-bit register
 * \date 2026-07-17
 */
typedef union reg32_t_ {
    uint32_t u32;     //!< unsigned
    int32_t i32;      //!< signed
    reg16_t reg16[2]; //!< 16-bit registers
    reg8_t reg8[4];   //!< 8-bit registers
    bits32_t bits;    //!< bitwise representation
} reg32_t;

/*!
 * \brief Type representing a 64-bit integer
 * \date 2026-07-17
 */
typedef union reg64_t_ {
    uint64_t u64;     // unsigned
    int64_t i64;      // signed
    reg32_t reg32[2]; //!< 32-bit registers
    reg16_t reg16[4]; //!< 16-bit registers
    reg8_t reg8[8];   //!< 8-bit registers
    bits64_t bits;    //!< bitwise representation
} reg64_t;

/*! \} */ // end of regtypes


/* ========================================================================== */
/*                       Static Function Definitions                          */
/* ========================================================================== */

/*!
 * \brief Quick check if x is a power of 2
 * 
 * \param x value to check
 * \return bool whether x is a power of 2
 * \date 2026-06-11
 */
static inline bool isPow2u(unsigned int x) {
    return (x != 0) && ((x & (x-1)) == 0);
}

/*!
 * \defgroup regutils
 * \brief Register utility functions for bit manipulation
 * \date 2026-06-11
 * \{
 */

//! \brief Extract a value from an 8-bit register
static inline uint8_t getReg8(uint8_t regVal, uint8_t mask, uint8_t shift) {
    return (regVal  & mask) >> shift;
}

static inline uint8_t setReg8(uint8_t regVal, uint8_t mask, uint8_t shift, 
                               uint8_t fieldVal) {
    return (regVal & ~mask) | ((fieldVal << shift) & mask);
}

static inline uint16_t getReg16(uint16_t regVal, uint16_t mask, uint16_t shift) {
    return (regVal  & mask) >> shift;
}

static inline uint16_t setReg16(uint16_t regVal, uint16_t mask, uint16_t shift, 
                               uint16_t fieldVal) {
    return (regVal & ~mask) | ((fieldVal << shift) & mask);
}

static inline uint32_t getReg32(uint32_t regVal, uint32_t mask, uint32_t shift) {
    return (regVal  & mask) >> shift;
}

static inline uint32_t setReg32(uint32_t regVal, uint32_t mask, uint32_t shift, 
                               uint32_t fieldVal) {
    return (regVal & ~mask) | ((fieldVal << shift) & mask);
}

/*! \} */ // end of regutils


/* ========================= BCD/Binary Converison ========================== */

/*!
 * \brief Convert 8-bit BCD value to regular binary
 * 
 * \param bcdVal 8-bit BCD value to convert to binary
 * \return uint8_t regular binary value decoded from BCD
 * \date 2026-06-11
 */
static inline uint8_t bcd2binu8(uint8_t bcdVal) {
    return ((bcdVal >> 4) * 10) + (bcdVal & 0xF);
}

/*!
 * \brief Convert 16-bit BCD value to regular binary
 * 
 * \param bcdVal 16-bit BCD value to convert to binary
 * \return uint16_t regular binary value decoded from BCD
 * \date 2026-06-11
 */
static inline uint16_t bcd2binu16(uint16_t bcdVal) {
    return (bcdVal >> 12)        * 1000 +
           ((bcdVal >> 8) & 0xF) * 100 +
           ((bcdVal >> 4) & 0xF) * 10 +
           (bcdVal & 0xF);
}

/* ========================================================================== */
/*                          Function Declarations                             */
/* ========================================================================== */

/*!
 * \brief Convert 32-bit BCD value to binary
 * 
 * \param bcdVal 32-bit BCD value to convert to binary
 * \return uint32_t regular binary value decoded from BCD
 * \date 2026-06-11
 */
uint32_t bcd2binu32(uint32_t bcdVal);

/* ========================= Binary/BCD Converison ========================== */

/*!
 * \brief Convert regular binary values to BCD
 * 
 * \param binVal 8-bit binary value to convert
 * \return uint8_t Equivalent BCD value
 * \date 2026-06-11
 */
uint8_t bin2bcdu8(uint8_t binVal);

#ifdef __cplusplus
}
#endif

#endif // BITTOOLS_H
