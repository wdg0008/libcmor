/*!
 * \file rawbytes.h
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Unions to have the compiler split types into smaller types
 * \version 0.1
 * \date 2026-12-06
 * 
 * \copyright Copyright (c) 2026
 * 
 */

#ifndef RAWBYTES_H
#define RAWBYTES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \brief Generic 16-bit data type
 * 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-06
 */
typedef union bits16 {
    int8_t i8[2];
    uint8_t u8[2];
    int16_t i16;
    uint16_t u16;
} Bits16;

/*!
 * \brief Generic 32-bit data type
 * 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-06
 */
typedef union bits32 {
    int8_t i8[4];
    uint8_t u8[4];
    int16_t i16[2];
    uint16_t u16[2];
    int32_t i32;
    uint32_t u32;
    float f32;
} Bits32;

/*!
 * \brief Generic 64-bit data type
 * 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-06
 */
typedef union bits64 {
    int8_t i8[8];
    uint8_t u8[8];
    int16_t i16[4];
    uint16_t u16[4];
    int32_t i32[2];
    uint32_t u32[2];
    int64_t i64;
    uint64_t u64;
    float f32[2];
    double f64;
} Bits64;

#ifdef __cplusplus
}
#endif

#endif // RAWBYTES_H