/*!
 * \file array.c
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \brief Provides function implementations for array manipulation.
 * \version 0.1
 * \date 2025-09-04
 * 
 * \copyright Copyright (c) 2025
 * 
 */


#include <stdbool.h>
#include <string.h>
#include <math.h>
#include "array.h"
#include "metamacros.h"
#include "compat.h"

/*!
 * \brief Defines functions to calculate array averages for various data types.
 * 
 * \version 0.1
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-08-31
 * \copyright Copyright (c) 2025
 */
#define GM_AVG_DEFINE(T) double Array_Avg_##T(const T* arr, size_t length) {\
    if (length == 0) {\
        return 0.0;\
    }\
    double sum = 0.0;\
    for (size_t i = 0; i < length; ++i) {\
        sum += arr[i];\
    }\
    return sum / length;\
}

TYPE_ITERATOR(GM_AVG_DEFINE) // Define average functions

#undef GM_AVG_DEFINE

#define GM_MAX_DEFINE(T) T Array_Max_##T(const T arr[], size_t length, size_t* max_idx) {\
    size_t maxpos = 0;\
    for (size_t i = 0; i < length; i++) {\
        if (arr[i] > arr[maxpos]) {\
            maxpos = i;\
        }\
    }\
    if (max_idx != NULL) {\
        *max_idx = maxpos;\
    }\
    return arr[maxpos];\
}

TYPE_ITERATOR(GM_MAX_DEFINE)

#undef GM_MAX_DEFINE

#define GM_MIN_DEFINE(T) T Array_Min_##T(const T arr[], size_t length, size_t* min_idx) {\
    size_t minpos = 0;\
    for (size_t i = 0; i < length; i++) {\
        if (arr[i] > arr[minpos]) {\
            minpos = i;\
        }\
    }\
    if (min_idx != NULL) {\
        *min_idx = minpos;\
    }\
    return arr[minpos];\
}

TYPE_ITERATOR(GM_MIN_DEFINE)

#undef GM_MIN_DEFINE

#define GM_POP_VAR_DEFINE(T) double Array_Pop_Var_##T(const T arr[], size_t length) {\
    double mean = Array_Avg_##T(arr, length);\
    double sum = 0;\
    for (size_t i = 0; i < length; i++) {\
        sum += pow((arr[i] - mean), 2);\
    }\
    return (sum / length);\
}

TYPE_ITERATOR(GM_POP_VAR_DEFINE)

#undef GM_POP_VAR_DEFINE

#define GM_POP_STD_DEFINE(T) double Array_Pop_Std_##T(const T arr[], size_t length) {\
    return sqrt(Array_Pop_Var_##T(arr, length));\
}

TYPE_ITERATOR(GM_POP_STD_DEFINE)

#undef GM_POP_STD_DEFINE

#define GM_SMP_VAR_DEFINE(T) double Array_Smp_Var_##T(const T arr[], size_t length) {\
    double mean = Array_Avg_##T(arr, length);\
    double sum = 0;\
    for (size_t i = 0; i < length; i++) {\
        sum += pow((arr[i] - mean), 2);\
    }\
    return (sum / (length-1));\
}

TYPE_ITERATOR(GM_SMP_VAR_DEFINE)

#undef GM_SMP_VAR_DEFINE

#define GM_SMP_STD_DEFINE(T) double Array_Smp_Std_##T(const T arr[], size_t legnth) {\
    return sqrt(Array_Smp_Var_##T(arr, legnth));\
}

TYPE_ITERATOR(GM_SMP_STD_DEFINE)

#undef GM_SMP_STD_DEFINE

#define CONVOLVE_DEFINE(T) \
void convolve_##T(const T* RESTRICT x, size_t x_len, \
                  const T* RESTRICT h, size_t h_len, \
                  T* RESTRICT y, size_t y_len) { \
    if (!x || !h || !y) return; \
    if (x_len == 0 || h_len == 0 || y_len == 0) return; \
    if (y_len < x_len + h_len - 1) return; \
    \
    memset(y, 0, y_len * sizeof(T)); \
    \
    for (size_t n = 0; n < x_len + h_len - 1; n++) { \
        size_t m_min = (n >= h_len - 1) ? (n - (h_len - 1)) : 0; \
        size_t m_max = (n < x_len - 1) ? n : (x_len - 1); \
        for (size_t m = m_min; m <= m_max; m++) { \
            y[n] += x[m] * h[n - m]; \
        } \
    } \
}

    TYPE_ITERATOR(CONVOLVE_DEFINE) // Define convolution functions

#undef CONVOLVE_DEFINE