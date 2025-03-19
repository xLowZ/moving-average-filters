/**
 * Exponential Moving Average (EWMA) Filter - Function-Based Implementation
 * 
 * Description:
 *   Header file for the function-based implementation of the EWMA filter.
 *   This version provides a lightweight exponential smoothing algorithm
 *   without requiring instance allocation.
 *
 * Author: Eng. xLowZ
 * Date:   2025-03-17
 * Version: 1.0
 * License: MIT
 */

#ifndef EWMA_FILTER_FNC_H_
#define EWMA_FILTER_FNC_H_

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
    #include <stdint.h>
#endif

/* ======================================================================== */
/*  =--- Defines ---= */

#ifndef __cplusplus
    #if !defined(__STDC_VERSION__) || (__STDC_VERSION__ < 199901L)

        #include <limits.h> 

        typedef unsigned char  uint8_t;
        typedef signed char    int8_t;

        #if USHRT_MAX == 0xFFFF
            typedef unsigned short uint16_t;
            typedef signed short   int16_t;
        #elif UINT_MAX == 0xFFFF
            typedef unsigned int   uint16_t;
            typedef signed int     int16_t;
        #else
            #error "No 16-bit type found"
        #endif

        #if ULONG_MAX == 0xFFFFFFFFUL
            typedef unsigned long  uint32_t;
            typedef signed long    int32_t;
        #elif UINT_MAX == 0xFFFFFFFFU
            typedef unsigned int   uint32_t;
            typedef signed int     int32_t;
        #else
            #error "No 32-bit type found"
            #endif

    #else
        #include <stdint.h> 
    #endif 
#endif

/**
* Exponential Moving Average Filter to smooth ADC readings.
*/

/// @brief Retrieves an available EWMA filter instance.
/// @param alpha Smoothing factor as an integer value between 0 and 255, where a higher value gives more weight to new samples.
///
///        - `alpha = 0` heavily smooths the signal, making it slow to respond.
///
///        - `alpha = 255` results in no filtering (output equals input).
///
///        - Recommended values: 
///
///         - 192: Light filtering, fast response.
///
///         - 64: Strong filtering, slow response.
/// @returns `Filter_t*` - Pointer to an available `Filter_t` instance, or NULL if all instances are in use.
uint16_t EWMA_Filter(uint16_t sample, uint8_t alpha);

#ifdef __cplusplus
}
#endif

#endif /*  EWMA_FILTER_FNC_H_  */
