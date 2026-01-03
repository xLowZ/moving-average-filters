/*
* Simple Moving Average Filter Implementation File
*/


// ========================================================================
//  =--- Includes ---= 
#include "sma_filter.h"
#include <stddef.h>

// ========================================================================
//  =--- Defines/Macros ---=   

#ifdef ENABLE_GENERIC_WINDOW
    #define NEXT(pos, size) ((pos + 1) % size)  
    #define DIVIDE_ACC(acc, size) ((acc) / (size))
#else
    #define NEXT(pos, size) ((pos + 1) & (size - 1))  
    #define DIVIDE_ACC(acc, size) ((acc) >> FILTER_WINDOW_SHIFT)
#endif

#ifndef __cplusplus 
    #if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
        #include <stdbool.h>
    #else
        #ifndef true
            #define true  1
        #endif
        #ifndef false
            #define false 0
        #endif
    #endif
#endif

// ========================================================================
//  =--- Type Definitions ---=

#if !defined(__STDC_VERSION__) || (__STDC_VERSION__ < 199901L)
#else
/// @brief Structure for the moving average filter to smooth ADC readings.
struct SimpleMovingAverageFilter_s {
    uint16_t buffer_[FILTER_WINDOW_SIZE]; ///< Circular buffer for storing samples
    acc_t    acc_;                        ///< Accumulator for summing buffer values
    uint16_t value_;                      ///< Filtered output value
    uint8_t  index_;                      ///< Index for circular buffer
    bool     isInitialized_;              ///< Initialization flag
};
#endif


// ========================================================================

// Static instances of SMA_Filter_t
static SMA_Filter_t s_filters[MAX_FILTERS];

// ========================================================================

// ========================================================================
//  =--- Funtions Definitions ---=
// ========================================================================

// ========================================================================
//  =--- SMAF_Init Function ---=

/// @brief Initializes the filter structure.
/// @param filter Pointer to the filter instance.
void SMAF_Init(SMA_Filter_t *filter)
{
    uint8_t i;

    if(filter == NULL) 
        return;

    for(i = 0; i < FILTER_WINDOW_SIZE; i++) 
        filter->buffer_[i] = 0;
    
    filter->acc_           = 0;
    filter->value_         = 0;
    filter->index_         = 0;
    filter->isInitialized_ = true;

} // end SMAF_Init

// ========================================================================
//  =--- SMAF_Reset Function ---=

/// @brief Resets the filter, reinitializing all internal members.
/// @param filter Pointer to the filter instance.
void SMAF_Reset(SMA_Filter_t *filter)
{
    if(filter == NULL) 
        return;
        
    SMAF_Init(filter);

} // end SMAF_Reset

// ========================================================================
//  =--- SMAF_Create Function ---=

/// @brief Retrieves an available filter instance.
/// @returns `SMA_Filter_t*` - Pointer to an available `SMA_Filter_t` instance, or NULL if all instances are in use.
SMA_Filter_t* SMAF_Create(void)
{
    uint8_t i;

    for(i = 0; i < MAX_FILTERS; i++) 
    {
        if(!s_filters[i].isInitialized_) 
        {
            SMAF_Init(&s_filters[i]);
            return & s_filters[i];
        }
    }

    return NULL; // No available filter instances

} // end SMAF_Create

// ========================================================================
//  =--- SMAF_Update Function ---=

/// @brief Updates the filter with a new sample.
/// @param filter Pointer to the filter instance.
/// @param sample New sample value.
void SMAF_Update(SMA_Filter_t *filter, uint16_t sample)
{
    if(filter == NULL || !filter->isInitialized_)
        return;

    filter->acc_ -= filter->buffer_[filter->index_];
    filter->buffer_[filter->index_] = sample;
    filter->acc_ += sample;
    
    filter->index_ = NEXT(filter->index_, FILTER_WINDOW_SIZE);

    filter->value_ = DIVIDE_ACC(filter->acc_, FILTER_WINDOW_SIZE);    

} // end SMAF_Update

// ========================================================================
//  =--- SMAF_GetValue Function ---=

/// @brief Retrieves the filtered analog value.
/// @param filter Pointer to the filter instance.
/// @returns `uint16_t` The current filtered ADC value.
uint16_t SMAF_GetValue(const SMA_Filter_t *filter)
{
    return (filter != NULL && filter->isInitialized_) ? filter->value_ : 0;

} // end SMAF_GetValue

// ========================================================================
//  =--- SMAF_Release Function ---=

/// @brief Marks a filter instance as available for reuse and invalidates the caller's pointer.
/// @param filter Pointer to the filter instance. The pointer will be set to NULL after release.
void SMAF_Release(SMA_Filter_t **filter)
{
    if(filter == NULL || *filter == NULL)
        return;

    SMAF_Reset(*filter);

    (*filter)->isInitialized_ = false; 

    *filter = NULL;

} // end SMAF_Release
