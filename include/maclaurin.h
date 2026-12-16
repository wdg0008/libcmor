/*!
 * \file maclaurin.h
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Maclaurin series approximations for several common analytic functions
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

/*! Highest-order series term to consider */
#define N 9

double mcl_exp(double x);

double mcl_mercator(double x);

double mcl_sin(double x);

double mcl_cos(double x);

double mcl_tan(double x);

double mcl_asin(double x);

double mcl_acos(double x);

double mcl_atan(double x);

double mcl_sinh(double x);

double mcl_cosh(double x);

double mcl_asinh(double x);

double mcl_atanh(double x);

#ifdef __cplusplus
}
#endif

#endif