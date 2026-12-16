/*!
 * \file radar.h
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Utilities for working with radar data
 * \version 0.1
 * \date 2026-12-16
 * 
 * \copyright Copyright (c) 2026
 */

#ifndef RADAR_H
#define RADAR_H

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * \brief Albersheim's equation to approximate noncoherent integration
 * 
 * \param[in] Pfa Probability of false alarm
 * \param[in] Pd Probability of detection
 * \param[in] N Number of pulses to integrate noncoherently
 * \return double 
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-16
 */
double albersheimEq(double Pfa, double Pd, unsigned int N);

#ifdef __cplusplus
}
#endif

#endif // RADAR_H