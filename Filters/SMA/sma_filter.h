/**
 * Simple Moving Average (SMA) Filter - Instance-Based Implementation
 * 
 * Description:
 *   Header file for the instance-based implementation of the SMA filter.
 *   This version manages filter instances dynamically for independent filtering.
 *
 * Author: Eng. xLowZ
 * Date:   2025-03-17
 * Version: 1.0
 * License: MIT
 */

#ifndef SMA_FILTER_H_
#define SMA_FILTER_H_

#ifdef __cplusplus
extern "C" {
#endif


// ========================================================================
//  =--- Includes ---=   
// ========================================================================
#ifdef __cplusplus
    #include <stdint.h>
#endif
#include "fconfig.h"


// ========================================================================
//  =--- Defines ---=   
// ========================================================================
#ifndef FILTER_WINDOW_SIZE
    #if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
        #warning "FILTER_WINDOW_SIZE not defined, defaulting to 8."
    #endif
    #define FILTER_WINDOW_SIZE 8 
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

        /// @brief Structure for the moving average filter to smooth ADC readings.
        struct SimpleMovingAverageFilter_s {
            uint16_t buffer_[FILTER_WINDOW_SIZE]; ///< Circular buffer for storing samples
            uint16_t acc_;                        ///< Accumulator for summing buffer values
            uint16_t value_;                      ///< Filtered output value
            uint8_t  index_;                      ///< Index for circular buffer
            bool_t   isInitialized_;              ///< Initialization flag
        };
    #else
        #include <stdint.h> 
    #endif
#endif

#ifndef MAX_FILTERS
    #if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
        #warning "MAX_FILTERS not defined, default to 2."
    #endif
    #define MAX_FILTERS 2 
#endif
 
#if(FILTER_WINDOW_SIZE & (FILTER_WINDOW_SIZE - 1)) != 0
    #if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
        #warning "FILTER_WINDOW_SIZE must be a power of 2 for better performance (e.g., 2, 4, 8, 16...)"
    #endif
    #define ENABLE_GENERIC_WINDOW
#endif

#ifndef ENABLE_GENERIC_WINDOW
    #define LOG2_2   1
    #define LOG2_4   2
    #define LOG2_8   3
    #define LOG2_16  4
    #define LOG2_32  5
    #define LOG2_64  6
    #define LOG2_128 7
    #define LOG2_256 8

    #define EXPAND_MACRO(x) LOG2_##x
    #define LOG2(x) EXPAND_MACRO(x)

    #define FILTER_WINDOW_SHIFT LOG2(FILTER_WINDOW_SIZE) 
#endif

#if FILTER_WINDOW_SIZE < 2
    #if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
        #error "FILTER_WINDOW_SIZE must be at least 2."
    #endif    
#endif

#if FILTER_WINDOW_SIZE > 64
    #if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
        #warning "FILTER_WINDOW_SIZE is too large! It may consume too much RAM."
    #endif
#endif

#if (FILTER_WINDOW_SIZE <= 16 && ADC_RES == 12) || \
    (FILTER_WINDOW_SIZE <= 64 && ADC_RES == 10) || \
    (FILTER_WINDOW_SIZE <= 256 && ADC_RES == 8) || \
    (FILTER_WINDOW_SIZE <= 128 && ADC_RES == 9)
    typedef uint16_t acc_t;
#else
    typedef uint32_t acc_t;
#endif
    

// ========================================================================
//  =--- Typedefs ---=   
// ========================================================================

typedef struct SimpleMovingAverageFilter_s SMA_Filter_t;

// ========================================================================
//  =--- Public Functions Declarations ---=   
// ========================================================================

SMA_Filter_t* SMAF_Create   (void);
uint16_t      SMAF_GetValue (const SMA_Filter_t* filter);
void          SMAF_Update   (SMA_Filter_t* filter, uint16_t sample);
void          SMAF_Reset    (SMA_Filter_t* filter);
void          SMAF_Release  (SMA_Filter_t** filter);

#ifdef __cplusplus
}
#endif

#endif /*  SMA_FILTER_H_  */
