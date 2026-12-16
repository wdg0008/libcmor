/*!
 * \file radar.c
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Implements radar-related utility functions
 * \version 0.1
 * \date 2026-12-16
 * 
 * \copyright Copyright (c) 2026
 */

#include "radar.h"

#include <math.h>
#include <assert.h>

double albersheimEq(double Pfa, double Pd, unsigned int N) {
    assert(Pfa > 0 && Pfa < 1 && "Valid Probability");
    assert(Pd > 0 && Pd < 1   && "Valid Probability");
    assert(N > 1 && "At least one pulse integrated");

    double A = log(0.62 / Pfa);
    double B = log(Pd / (1 - Pd));

    double SNR = (4.54 / sqrt(N + 0.44)) + 6.2;
    SNR *= log10(A + 0.12*A*B + 1.7*B);
    SNR += -5 * log10(N);
    return SNR;
}