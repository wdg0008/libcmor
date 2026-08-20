/*!
 * \file compat.h
 * \brief Compatability tools for portable C17 code
 * \details This header provides macros for compiler-specific attributes,
 * packing, and other keywords since MSVC is bad at standards conformance.
 * 
 * \version 0.1
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-08-10
 * \copyright Copyright (c) 2026
 */

// clang-format Language: C

#ifndef COMPAT_H
#define COMPAT_H

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

/*!
 * \defgroup COMPILER_SUPPORT
 * \brief Tools for common, pre-C23 attribute spelling and pragma portability
 * \remarks Checks for compiler defines and maps between GCC/MSVC automagically * 
 * \date 2026-07-28
 * @{
 */

/*!
 * \def COMPILER_STYLE_GCC
 * \brief Use GCC-style attributes and syntax
 */

/*!
* \def COMPILER_STYLE_MSVC
* \brief Use MSVC-style attributes and syntax
*/

#if defined(__GNUC__) || defined(__clang__) || defined(__ti__)
    #define COMPILER_STYLE_GCC 1
#elif defined(_MSC_VER)
    #define COMPILER_STYLE_MSVC 1
#endif

/*!
 * \def PACK_PUSH
 * \brief Enforces 1-byte memory alignment through compiler packing pragmas
 *
 * This macro should be placed immediately above any packed structure definition.
 * It uses the C99 standard _Pragma() operator to invoke compiler-specific
 * packing declarations, which just so happen to be the same.
 * 
 * \note Supported on GCC, clang, and MSVC (with fallback)
 * \warning Must pair with PACK_POP to prevent nesting of pack pragmas!
 * \sa PACK_POP
 * 
 * \date 2026-06-11
 */

 /*!
 * \def PACK_POP
 * \brief Ends 1-byte memory alignment through compiler packing pragmas
 *
 * This macro should be placed immediately after any packed structure definition.
 * It uses the C99 standard _Pragma() operator to invoke compiler-specific
 * packing declarations, which just so happen to be the same.
 * 
 * \note Supported on GCC, clang, and MSVC (with fallback)
 * \warning Must be paired with PACK_PUSH to end packed section!
 * \sa PACK_PUSH
 * 
 * \date 2026-06-11
 */


#if COMPILER_STYLE_GCC || (defined(_MSVC_TRADITIONAL) && _MSVC_TRADITIONAL == 0)
    /* Standard C99 _Pragma usage unless old MSVC */
    #define PACK_PUSH _Pragma("pack(push,1)")
    #define PACK_POP  _Pragma("pack(pop)")
#elif defined (COMPILER_STYLE_MSVC)
    /* Fallback for MSVC without /std:c11 */
    #define PACK_PUSH __pragma(pack(push,1))
    #define PACK_POP  __pragma(pack(pop))
#else
    #warning "Compiler does not support structure packing."
    #define PACK_PUSH
    #define PACK_POP
#endif

/*!
 * \def ALIGNED
 * \brief Function-like macro ensuring n-byte alignment of data
 */
#if COMPILER_STYLE_GCC
    #define ALIGNED(n) __attribute__((aligned(n)))
#elif COMPILER_STYLE_MSVC
    #define ALIGNED(n) __declspec(align(n))
#else
    #warning "Compiler does not support alignment."
    #define ALIGNED(n)
#endif

/*!
 * \def NORETURN
 * \brief Marks a function that never returns, like an infinite loop
 */

#if COMPILER_STYLE_GCC
    #define NORETURN __attribute__((noreturn))
#elif COMPILER_STYLE_MSVC
    #define NORETURN __declspec(noreturn)
#else
    #warning "Compiler does not support noreturn attribute."
    #define NORETURN
#endif

/*!
 * \def UNUSED
 * \brief Marks a function or variable that is not used
 */

#if COMPILER_STYLE_GCC
    #define UNUSED __attribute__((unused))
#elif COMPILER_STYLE_MSVC
    #define UNUSED __pragma(warning(suppress:4100 4101))
#else
    #warning "Compiler does not support unused attribute."
    #define UNUSED
#endif

/*!
 * \def WEAK
 * \brief Marks functions linker can replace with stronger definition
 */

#if COMPILER_STYLE_GCC
    #define WEAK __attribute__((weak))
#elif COMPILER_STYLE_MSVC
#define WEAK __declspec(selectany)
#else
    #warning "Compiler does not support weak attribute."
    #define WEAK
#endif

/*!
 * \def NOINLINE
 * \brief Prevent the compiler from inlining a function
 */

#if COMPILER_STYLE_GCC
    #define NOINLINE __attribute__((noinline))
#elif COMPILER_STYLE_MSVC
    #define NOINLINE __declspec(noinline)
#else
    #warning "Compiler does not support prevention of inlining."
    #define NOINLINE
#endif

/*!
 * \def ALWAYS_INLINE
 * \brief Attempt to force the compiler to always inline a function call
 */

#if COMPILER_STYLE_GCC
    #define ALWAYS_INLINE __attribute__((always_inline))
#elif COMPILER_STYLE_MSVC
    // See Documentation: https://learn.microsoft.com/en-us/cpp/cpp/inline-functions-cpp
    #define ALWAYS_INLINE __forceinline
#else
    #warning "Compiler does not support forced inlining."
    #define ALWAYS_INLINE
#endif

/*!
 * \def DEPRECATED
 * \brief Mark a function as deprecated and emit warnings on usage
 */

#if COMPILER_STYLE_GCC
    #define DEPRECATED __attribute__((deprecated))
#elif COMPILER_STYLE_MSVC
    // See Documentation: https://learn.microsoft.com/en-us/cpp/cpp/inline-functions-cpp
    #define DEPRECATED __declspec(deprecated)
#else
    #warning "Compiler does not support forced inlining."
    #define DEPRECATED
#endif

/*! @} */ // end of COMPILER_SUPPORT

/*!
 * \defgroup CXX_SUPPORT
 * \brief Tools for C++ compatibility
 * \details Maps between C and C++ compilers for extern "C", restrict , and standard header files.
 * \date 2026-08-10
 * @{
 */

/*!
 * \def RESTRICT_FUN
 * \brief Mark the pointer returned from a function as restricted, meaning it does not alias any other pointer
 * \note Apply this to the function declaration, not its parameters
 * \date 2026-08-10
 */

 /*!
 * \def RESTRICT_VAR
 * \brief Mark a pointer variable as restricted, meaning it does not alias any other pointer
 * \note Apply this to the function parameters, not its declaration
 * \date 2026-08-10
 */

#ifdef __cplusplus
    #if COMPILER_STYLE_GCC
        #define RESTRICT_FUN __restrict__
        #define RESTRICT_VAR __restrict__
    #elif COMPILER_STYLE_MSVC // just had to be different...
        #define RESTRICT_FUN __declspec(restrict)
        #define RESTRICT_VAR __restrict
    #endif
#else
    #define RESTRICT_FUN restrict /* standard keyword */
    #define RESTRICT_VAR restrict /* standard keyword */
#endif

/*!
 * \def STDH
 * \brief Include a standard C header file as a macro, with C++ compatibility
 * \warning Make sure to include this first for these macros to work properly!
 * \param name The name of the standard C header file (without the .h extension)
 * \author William (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-08-10
 * \copyright Copyright (c) 2026
 */

#ifdef __cplusplus
    #define STDH(name) <c##name>
#else
    #define STDH(name) <name.h>
#endif

/*!
 * \def EXC
 * \brief Marks a function as having C linkage for C++ compilers
 */

/*!
 * \def EXC_PUSH
 * \brief Marks the beginning of a block of C linkage functions for C++ compilers
 */

/*!
 * \def EXC_POP
 * \brief Marks the end of a block of C linkage functions for C++ compilers
 */

#ifdef __cplusplus
    #define EXC      extern "C"
    #define EXC_PUSH extern "C" {
    #define EXC_POP  }
#else
    #define EXC
    #define EXC_PUSH
    #define EXC_POP
#endif

/*! @} */ // end of CXX_SUPPORT

#ifdef __cplusplus
}
#endif

#endif // COMPAT_H