/**
 * Simple Moving Average (SMA) Filter - Function-Based Implementation
 * 
 * Description:
 *   Header file for the function-based implementation of the SMA filter.
 *   This version provides a lightweight moving average calculation without
 *   requiring instance allocation.
 *
 * Author: Eng. xLowZ
 * Date:   2025-03-17
 * Version: 1.0
 * License: MIT
 */

#ifndef SMA_FILTER_FNC_H_
#define SMA_FILTER_FNC_H_

#ifdef __cplusplus
extern "C" {
#endif

/* ======================================================================== */
/*  =--- Includes ---= */
#ifdef __cplusplus
    #include <stdint.h>
#endif
#include "fconfig.h"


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

#ifndef FILTER_WINDOW_SIZE
    #if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
        #warning "FILTER_WINDOW_SIZE not defined, defaulting to 8."
    #endif
    #define FILTER_WINDOW_SIZE 8 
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

/* ======================================================================== */

/**
 * Computes the Simple Moving Average (SMA) of the last N samples.
 * Uses a circular buffer for efficient updates.
 *
 * @param sample New input sample value.
 * @return Filtered value.
 */
uint16_t SMA_Filter(uint16_t sample);


#ifdef __cplusplus
}
#endif

#endif /*  SMA_FILTER_FNC_H_  */
