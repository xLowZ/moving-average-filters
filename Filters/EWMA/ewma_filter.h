/**
 * Exponential Moving Average (EWMA) Filter
 * 
 * Description:
 *   Header file for the EWMA filter implementation. Provides a lightweight 
 *   exponential smoothing algorithm to filter noisy signals.
 * 
 * Author: Eng. xLowZ
 * Date:   2025-03-17
 * Version: 1.0
 * License: MIT
 */

#ifndef EWMA_FILTER_H_
#define EWMA_FILTER_H_

#ifdef __cplusplus
extern "C" {
#endif

// ========================================================================
//  =--- Includes ---= 
#ifdef __cplusplus
    #include <stdint.h>
#endif
#include "fconfig.h"

// ========================================================================
//  =--- Defines ---=   

#ifndef MAX_FILTERS
    #if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
        #warning "MAX_FILTERS not defined, default to 2."
    #endif
    #define MAX_FILTERS 2 
#endif

#ifndef __cplusplus
    #if !defined(__STDC_VERSION__) || (__STDC_VERSION__ < 199901L)

        #include <limits.h> 

        typedef unsigned char  uint8_t;
        typedef signed char    int8_t;
        typedef unsigned char  bool_t;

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
        
        /// @brief Structure for the moving average filter to smooth ADC readings (0-1 maped through 0-255).
        struct ExponentialMovingAverageFilter_s {
            uint16_t value_;
            uint8_t  alpha_; 
            bool_t   isInitialized_;
        };
    #else
        #include <stdint.h> 
    #endif
#endif

// ========================================================================
//  =--- Typedefs ---=   

typedef struct ExponentialMovingAverageFilter_s EWMA_Filter_t;

// ========================================================================
//  =--- Public Functions Declarations ---=   

EWMA_Filter_t* EWMA_Create   (uint8_t alpha);
uint16_t       EWMA_GetValue (const EWMA_Filter_t* filter);
void           EWMA_Update   (EWMA_Filter_t* filter, uint16_t sample);
void           EWMA_SetAlpha (EWMA_Filter_t* filter, uint8_t newAlpha);
void           EWMA_Reset    (EWMA_Filter_t* filter);
void           EWMA_Release  (EWMA_Filter_t** filter);

#ifdef __cplusplus
}
#endif

#endif /* EWMA_FILTER_H_ */
