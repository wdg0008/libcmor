/*!
 * \file maclaurin.h
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Maclaurin series approximations for several common analytic functions
 * \remark Only considers real-valued inputs and outputs
 * 
 * These functions all use a fixed number of terms in the series to calculate
 * an approximation of the actual functions. They may converge slowly.
 *
 * \warning Uses assertions to check input falls within convergence ranges
 * \version 0.1
 * \date 2026-12-16
 * 
 * \copyright Copyright (c) 2026
 */

#ifndef MACLAURIN_H
#define MACLAURIN_H

#ifdef __cplusplus
extern "C" {
#endif

/*! Highest factorial the function will cache and allow as an argument */
#define MAX_FACT_IDX 32

/*!
 * \brief Compute the factorial of n
 * 
 * \param n Must be less than MAX_FACT_IDX
 * \return double The floating-point approximation of n!
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_factorial(unsigned short n);

/*!
 * \brief The maclaurin series approximatio of exp(x)
 * 
 * \param x The exponent to calculate
 * \return double
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_exp(double x);

/*!
 * \brief Comptues ln(x) using Maclaurin/Mercator series for ln(1+x)
 * \warning Only converges on 0 <= x <= 2
 * 
 * \param x 
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_log(double x);

/*!
 * \brief Approximates the sine of x in radians using Maclaurin series
 * 
 * \param x Angle (in radians)
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_sin(double x);

/*!
 * \brief Approximates the cosine of x in radians using Maclaurin series
 * 
 * \param x Angle (in radians)
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_cos(double x);

/*!
 * \brief Approximates the tangent of x in radians using Maclaurin series
 * \warning Do not use near +/- PI/2 where the divisor goes to zero!
 * 
 * \param x Angle (in radians)
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_tan(double x);

/*!
 * \brief Approximates the inverse sine of a number using Maclaurin series
 * \warning The function is continuous everywhere; series only converges on |x| <= 1 
 *
 * \param x 
 * \return double Angle (radians)
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_asin(double x);

/*!
 * \brief Approximates the inverse cosine of a number using Maclaurin series
 * \warning Uses the \ref mcl_asin function internally
 *
 * \param x 
 * \return double Angle (radians)
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_acos(double x);

/*!
 * \brief Approximates the inverse tangent of a number using Maclaurin series
 * \warning The function is continuous everywhere; series only converges on |x| <= 1
 * 
 * \param x 
 * \return double Angle (radians)
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_atan(double x);

/*!
 * \brief Approximates the hyperbolic sine of a number using Maclaurin series
 * 
 * \param x 
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_sinh(double x);

/*!
 * \brief Approximates the hyperbolic cosine of a number using Maclaurin series
 * 
 * \param x 
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_cosh(double x);

/*!
 * \brief Approximates the hyperbolic tangent of a number using Maclaurin series
 * \remarks Because cosh(x) is never 0 for real x, this has no forbidden values
 * 
 * \param x 
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_tanh(double x);

/*!
 * \brief Approximates the inverse hyperbolic sine of a number using Maclaurin series
 * \warning The function is continuous everywhere; series only converges on |x| <= 1
 * 
 * \param x 
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_asinh(double x);

// acosh is apparently really awful

/*!
 * \brief Approximates the inverse hyperbolic tangent of a number using Maclaurin series
 * \warning The function is continuous everywhere; series only converges on |x| <= 1
 * 
 * \param x 
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double mcl_atanh(double x);

#ifdef __cplusplus
}
#endif

#endif