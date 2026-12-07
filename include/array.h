/*!
 * \file array.h
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \brief Provides array manipulation utilities (averaging, sorting, swapping, etc.)
 * \remarks Makes extensive use of C11 _Generic for type-generic programming.
 * Also uses \ref metamacros.h for iterating thhrough all of those types.
 *
 * \version 0.1
 * \date 2025-09-04
 * 
 * \copyright Copyright (c) 2025
 * 
 */

#ifndef ARRAY_H
#define ARRAY_H

#include <stddef.h>
#include <stdint.h>
#include "compat.h"
#include "metamacros.h"

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \brief Shorthand for declaring average functions for different types.
 * 
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-08-31
 */
#define GM_AVG_DECLARE(T) double Array_Avg_##T(const T* arr, size_t length);

    TYPE_ITERATOR(GM_AVG_DECLARE) // Declare average functions

#undef GM_AVG_DECLARE

/*!
 * \brief Generic macro to compute the average of an array.
 * 
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-08-31
 */
#define Array_Avg(arr, length) (_Generic((arr), \
    TYPE_PTR_TABLE(Array_Avg) \
)(arr, length))

#define GM_MAX_DECLARE(T) T Array_Max_##T(const T arr[], size_t length, size_t* max_idx);

    TYPE_ITERATOR(GM_MAX_DECLARE)

#undef GM_MAX_DECLARE

/*!
 * \brief Generic macro to compute max of an array and, optionally, its index
 * 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-06
 */
#define Array_Max(arr, length, max_idx) (_Generic((arr), \
    TYPE_PTR_TABLE(Array_Max) \
)(arr, length, max_idx))

#define GM_MIN_DECLARE(T) T Array_Min_##T(const T arr[], size_t length, size_t* min_idx);

    TYPE_ITERATOR(GM_MIN_DECLARE)

#undef GM_MIN_DECLARE

/*!
 * \brief Generic macro to compute min of an array and, optionally, its index
 * 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-06
 */
#define Array_Min(arr, length, min_idx) (_Generic((arr), \
    TYPE_PTR_TABLE(Array_Min) \
)(arr, length, min_idx))

#define GM_POP_VAR_DECLARE(T) double Array_Pop_Var_##T(const T arr[], size_t length);

    TYPE_ITERATOR(GM_POP_VAR_DECLARE)

#undef GM_POP_VAR_DECLARE

/*!
 * \brief Generic macro to compute population variance of an array
 * 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-06
 */
#define Array_Pop_Var(arr, length) (_Generic((arr), \
    TYPE_PTR_TABLE(Array_Pop_Var) \
)(arr, length, min_idx))

#define GM_POP_STD_DECLARE(T) double Array_Pop_Std_##T(const T arr[], size_t length);

    TYPE_ITERATOR(GM_POP_STD_DECLARE)

#undef GM_POP_STD_DECLARE

/*!
 * \brief Generic macro to compute population standard deviation of an array
 * 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-06
 */
#define Array_Pop_Std(arr, length) (_Generic((arr), \
    TYPE_PTR_TABLE(Array_Pop_Std) \
)(arr, length, min_idx))

#define GM_SMP_VAR_DECLARE(T) double Array_Smp_Var_##T(const T arr[], size_t length);

    TYPE_ITERATOR(GM_SMP_VAR_DECLARE)

#undef GM_SMP_VAR_DECLARE

/*!
 * \brief Generic macro to compute unbiased sample variance of an array
 * 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-06
 */

#define Array_Smp_Var(arr, length) (_Generic((arr), \
    TYPE_PTR_TABLE(Array_Smp_Var) \
)(arr, length, min_idx))

#define GM_SMP_STD_DECLARE(T) double Array_Smp_Std_##T(const T arr[], size_t length);

    TYPE_ITERATOR(GM_SMP_STD_DECLARE)

#undef GM_SMP_STD_DECLARE

/*!
 * \brief Generic macro to compute sample standard deviation of an array
 * 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-06
 */

#define Array_Smp_Std(arr, length) (_Generic((arr), \
    TYPE_PTR_TABLE(Array_Smp_Std) \
)(arr, length, min_idx))

#define CONVOLVE_DECLARE(T) \
void convolve_##T(const T* RESTRICT x, size_t x_len, \
                  const T* RESTRICT h, size_t h_len, \
                  T* RESTRICT y, size_t y_len);

    TYPE_ITERATOR(CONVOLVE_DECLARE) // Declare convolution functions

#undef CONVOLVE_DECLARE

/*!
 * \brief Macro for generic convolution function definitions.
 * \remarks Computes the discrete linear convolution of two sequences.
 * This implementation uses the direct summation method in O(N*M) time complexity.
 * \warning The output array y must be preallocated and of sufficient size (at least x_len + h_len - 1).
 * For invalid inputs (NULL pointers or zero lengths), the function does nothing. 
 *
 * \param x Input array (signal).
 * \param x_len Number of elements in input array x.
 * \param h Impulse response array (kernel).
 * \param h_len Number of elements in impulse response array h.
 * \param y Output array to store the convolution result.
 * \param y_len Number of elements in output array y.
 *
 * \version 0.1
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-13
 * \copyright Copyright (c) 2025
 */
#define convolve(x, x_len, h, h_len, y, y_len) _Generic((x), \
    TYPE_PTR_TABLE(convolve) \
)(x, x_len, h, h_len, y, y_len)

#ifdef __cplusplus
}
#endif

#endif // ARRAY_H
