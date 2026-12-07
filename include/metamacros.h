/*!
 * \file metamacros.h
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \brief Includes macros for metaprogramming tasks in C.
 * \remarks Type iteration and generic function mapping are cool, but gross.
 *
 * This was inspired by generic programming in C++ templates.
 * It turns out that C11's _Generic is powerful enough to do some of the same things.
 *
 * You start by writing a normal function that operates on a single type.
 * That type is typedef'd to something -- int, short, whatever.
 * Rewrite the function as a macro that takes the type as a parameter.
 * Call the macro once for each type you want to support.
 * Then, you can use _Generic to map a function name to each macro instantiation.
 *
 * Managing all these macros is a pain -- hence this file, AND MORE MACROS!
 *
 * \warning If you use these well, you may write more macros than C.
 *
 * \version 0.1
 * \date 2025-09-04
 *
 * "Your scientists were so preoccupied with whether or not they could,
 * they didn't stop to think if they should." - Dr. Ian Malcolm, Jurassic Park
 * 
 * \copyright Copyright (c) 2025
 * 
 */

#ifndef METAMACROS_H
#define METAMACROS_H

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \defgroup Stringitization
 * \brief Macro utilities for stringitizing and manipulating tokens
 * \{
 */

/*!
* \def PROTOSTR(x)
* \brief Stringitizes a value
*/
#define PROTOSTR(x) #x

/*!
* \def STR(x)
* \brief Expands a macro before stringitizing it
*/
#define STR(x) PROTOSTR(x)

/*!
 * \def PROTOCAT(a, b)
 * \brief Concatenates two tokens without expanding arguments
 */
#define PROTOCAT(a, b) a ## b

/*!
 * \def CAT(a, b)
 * \brief Expands arguments before concatenating them
 */
#define CAT(a, b) PROTOCAT(a, b)

#define CAT2(a, b)          CAT(a, b)
#define CAT3(a, b, c)       CAT(CAT(a, b), c)
#define CAT4(a, b, c, d)    CAT(CAT3(a, b, c), d)
#define CAT5(a, b, c, d, e) CAT(CAT4(a, b, c, d), e)

/*!
 * \def CAT_SELECT
 * \brief Uses reverse-ordered argument expansion to select proper arity CAT macro
 */
#define CAT_SELECT(_1, _2, _3, _4, _5, NAME, ...) NAME

/*!
 * \def CATN
 * \brief Fixed-arity variadic concatenation macro
 * \warning Only works with 2-5 parameters!
 */
#define CATN(...) \
    CAT_SELECT(__VA_ARGS__, CAT5, CAT4, CAT3, CAT2, CAT)(__VA_ARGS__)

/*! \} */ // end of Stringitization

/*!
 * \defgroup InitialMetamacros
 * \brief Initial utilities for template metaprogramming
 * \{
 */

/*!
 * \brief Iterates a macro or function over all supported types.
 * \remarks Useful for shortening repetitive declarations and definitions.
 *
 * This macro is used to define and declare eight functions in a single line.
 * \see QUICK_SORT_DECLARE and QUICK_SORT_DEFINE in quicksort.h for an example of its usage.
 * 
 * \version 0.1
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-04
 * \copyright Copyright (c) 2025
 */
#define TYPE_ITERATOR(FMACRO) \
    FMACRO(int8_t)            \
    FMACRO(int16_t)           \
    FMACRO(int32_t)           \
    FMACRO(int64_t)           \
    FMACRO(uint8_t)           \
    FMACRO(uint16_t)          \
    FMACRO(uint32_t)          \
    FMACRO(uint64_t)          \
    FMACRO(float)             \
    FMACRO(double)

/*!
 * \brief Maps a function to a supported type for _Generic usage.
 * 
 * \version 0.1
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-04
 * \copyright Copyright (c) 2025
 */
#define FTYPE_MAP(FUNC, T) T: FUNC##_##T

/*!
 * \brief Expands a _Generic mapping to function implementations for all supported types.
 * 
 * \version 0.1
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-04
 * \copyright Copyright (c) 2025
 */
#define TYPE_TABLE(FUNC)       \
    FTYPE_MAP(FUNC, int8_t),   \
    FTYPE_MAP(FUNC, int16_t),  \
    FTYPE_MAP(FUNC, int32_t),  \
    FTYPE_MAP(FUNC, int64_t),  \
    FTYPE_MAP(FUNC, uint8_t),  \
    FTYPE_MAP(FUNC, uint16_t), \
    FTYPE_MAP(FUNC, uint32_t), \
    FTYPE_MAP(FUNC, uint64_t), \
    FTYPE_MAP(FUNC, float),    \
    FTYPE_MAP(FUNC, double)

/*!
 * \brief Maps a function to a pointer of a supported type for _Generic usage.
 * 
 * \version 0.1
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2025-09-04
 * \copyright Copyright (c) 2025
 */
#define FPTR_MAP(FUNC, T) T*: FUNC##_##T
    
#define TYPE_PTR_TABLE(FUNC)  \
    FPTR_MAP(FUNC, int8_t),   \
    FPTR_MAP(FUNC, int16_t),  \
    FPTR_MAP(FUNC, int32_t),  \
    FPTR_MAP(FUNC, int64_t),  \
    FPTR_MAP(FUNC, uint8_t),  \
    FPTR_MAP(FUNC, uint16_t), \
    FPTR_MAP(FUNC, uint32_t), \
    FPTR_MAP(FUNC, uint64_t), \
    FPTR_MAP(FUNC, float),    \
    FPTR_MAP(FUNC, double)

/*! \} */ // end of InitialMetamacros

/*!
 * \defgroup StdIntMetamacros
 * \brief Template-based metaprogramming for standard fixed-width types
 * \{
 */

#define STDINT_TYPE_MAP(FMACRO) \
    FMACRO(i8,  int8_t)         \
    FMACRO(i16, int16_t)        \
    FMACRO(i32, int32_t)        \
    FMACRO(i64, int64_t)        \
    FMACRO(u8,  uint8_t)        \
    FMACRO(u16, uint16_t)       \
    FMACRO(u32, uint32_t)       \
    FMACRO(u64, uint64_t)

#define STDINT_CONST_TYPE_MAP(FMACRO) \
    FMACRO(ci8,  const int8_t)        \
    FMACRO(ci16, const int16_t)       \
    FMACRO(ci32, const int32_t)       \
    FMACRO(ci64, const int64_t)       \
    FMACRO(cu8,  const uint8_t)       \
    FMACRO(cu16, const uint16_t)      \
    FMACRO(cu32, const uint32_t)      \
    FMACRO(cu64, const uint64_t)

#define STDINT_ALL_TYPE_MAP(FMACRO) \
    STDINT_TYPE_MAP(FMACRO),        \
    STDINT_CONST_TYPE_MAP(FMACRO)

/*! \} */ // end of InitialMetamacros

/*!
 * \defgroup TypeMaps
 * \brief Template-based metaprogramming with mappings to annotations from types
 * \{
 */

#define INTEGRAL_TYPE_MAP(FMACRO) \
    FMACRO(c,   char)             \
    FMACRO(sc,  signed char)      \
    FMACRO(s,   short)            \
    FMACRO(i,   int)              \
    FMACRO(l,   long)             \
    FMACRO(ll,  long long)        \
    FMACRO(uc,  unsigned char)    \
    FMACRO(us,  unsigned short)   \
    FMACRO(ui,  unsigned int)     \
    FMACRO(ul,  unsigned long)    \
    FMACRO(ull, unsigned long long)

/*! Pass this to macros to map suffixes to type names */
 #define FLOAT_TYPE_MAP(FMACRO) \
    FMACRO(f,  float)           \
    FMACRO(d,  double)          \
    FMACRO(ld, long double)

#define FUND_TYPE_MAP(FMACRO) \
    INTEGRAL_TYPE_MAP(FMACRO) \
    FLOAT_TYPE_MAP(FMACRO)

// begin const type maps
#define INTEGRAL_CONST_TYPE_MAP(FMACRO) \
    FMACRO(c,   const char)             \
    FMACRO(sc,  const signed char)      \
    FMACRO(s,   const short)            \
    FMACRO(i,   const int)              \
    FMACRO(l,   const long)             \
    FMACRO(ll,  const long long)        \
    FMACRO(uc,  const unsigned char)    \
    FMACRO(us,  const unsigned short)   \
    FMACRO(ui,  const unsigned int)     \
    FMACRO(ul,  const unsigned long)    \
    FMACRO(ull, const unsigned long long)

 #define FLOAT_CONST_TYPE_MAP(FMACRO) \
    FMACRO(f,  const float)           \
    FMACRO(d,  const double)          \
    FMACRO(ld, const long double)

#define FUND_CONST_TYPE_MAP(FMACRO) \
    INTEGRAL_CONST_TYPE_MAP(FMACRO) \
    FLOAT_CONST_TYPE_MAP(FMACRO)

/*! \} */ // end of TypeMaps


#ifdef __cplusplus
}
#endif

#endif // METAMACROS_H
