/*
* Exponential Moving Average Filter Implementation File
*/

// ========================================================================
//  =--- Includes ---=   
#include "ewma_filter.h"
#include <stddef.h>  

// ========================================================================
//  =--- Macros ---=  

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
/// @brief Structure for the moving average filter to smooth ADC readings (0-1 maped through 0-255).
struct ExponentialMovingAverageFilter_s {
    uint16_t value_;
    uint8_t  alpha_; 
    bool     isInitialized_;
};
#endif

// ========================================================================

// Static instances of EFilter_t
static EFilter_t s_filters[MAX_FILTERS]; 

// ========================================================================

// ========================================================================
//  =--- Funtions Definitions ---=
// ========================================================================

// ========================================================================
//  =--- EWMA_Init Function ---=

/// @brief Initializes the filter structure.
/// @param filter Pointer to the filter instance.
/// @param alpha Smoothing factor (0-1 maped through integer value 0-255):
///
///   - 0: Maximum smoothing (slow response)
///
///   - 255: No smoothing (output = input)
void EWMA_Init(EFilter_t *filter, uint8_t alpha) 
{
    if(filter == NULL) 
        return;

    filter->alpha_         = alpha; 
    filter->value_         = 0;
    filter->isInitialized_ = true;

} // end EWMA_Init

// ========================================================================
//  =--- EWMA_Reset Function ---=

/// @brief Resets the filter, reinitializing all internal members.
/// @param filter Pointer to the filter instance.
void EWMA_Reset(EFilter_t *filter)
{
    if(filter == NULL) 
        return;
        
    EWMA_Init(filter, filter->alpha_);

} // end EWMA_Reset

// ========================================================================
//  =--- EWMA_Create Function ---=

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
/// @returns `EFilter_t*` - Pointer to an available `EFilter_t` instance, or NULL if all instances are in use.
EFilter_t* EWMA_Create(uint8_t alpha) 
{
    uint8_t i;

    for(i = 0; i < MAX_FILTERS; i++) 
    {
        if(!s_filters[i].isInitialized_) 
        {
            EWMA_Init(&s_filters[i], alpha);
            return & s_filters[i];
        }
    }

    return NULL; // No available filter instances

} // end EWMA_Create


// ========================================================================
//  =--- EWMA_Update Function ---=

/// @brief Updates the filter with a new sample.
/// @param filter Pointer to the filter instance.
/// @param sample New sample value.
void EWMA_Update(EFilter_t *filter, uint16_t sample)
{
    uint32_t term1, term2;

    if(filter == NULL || !filter->isInitialized_) 
        return;
    
    term1 = (uint32_t)filter->alpha_ * sample;        
    term2 = (uint32_t)(255 - filter->alpha_) * filter->value_; 

    // EWMA formula: value = (alpha * sample + (255 - alpha) * value) / 256
    // filter->value_ = (uint16_t)((term1 + term2) >> 8);

    // EWMA formula with rounding: value = (alpha * sample + (255 - alpha) * value) / 256
    filter->value_ = (uint16_t)(((term1 + term2) + 128) >> 8);

    /*
        // EWMA formula: value = (alpha * sample + (255 - alpha) * value) / 256
        filter->value_ = (uint16_t) (
            ((uint32_t)filter->alpha_ * sample + (uint32_t)(255 - filter->alpha_) * filter->value_) >> 8 
        ); 
    */


} // end EWMA_Update

// ========================================================================
//  =--- EWMA_GetValue Function ---=

/// @brief Retrieves the filtered analog value.
/// @param filter Pointer to the filter instance.
/// @returns `uint16_t` The current filtered ADC value.
uint16_t EWMA_GetValue(const EFilter_t *filter) 
{
    return (filter != NULL && filter->isInitialized_) ? filter->value_ : 0;

} // end EWMA_GetValue


// ========================================================================
//  =--- EWMA_SetAlpha Function ---=

/// @brief Retrieves the filtered analog value.
/// @param filter Pointer to the filter instance.
/// @returns `uint16_t` The current filtered ADC value.
void EWMA_SetAlpha(EFilter_t *filter, uint8_t newAlpha)
{
    if(filter == NULL)
        return;
    
    filter->alpha_ = newAlpha;

} // end EWMA_SetAlpha

// ========================================================================
//  =--- EWMA_Release Function ---=

/// @brief Marks a filter instance as available for reuse and invalidates the caller's pointer.
/// @param filter Pointer to the filter instance. The pointer will be set to NULL after release.
void EWMA_Release(EFilter_t **filter)
{
    if(filter == NULL || *filter == NULL)
        return;

    EWMA_Reset(*filter);

    (*filter)->isInitialized_ = false; 

    *filter = NULL;

} // end EWMA_Release
