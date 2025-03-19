/* ======================================================================== */
/*  =--- Includes ---= */ 

#include "ewma_fnc.h"

/* ======================================================================== */
/*  =--- Moving Average Filter Function ---= */

/// @brief Retrieves an available EWMA filter instance.
/// @param sample New sample value.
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
uint16_t EWMA_Filter(uint16_t sample, uint8_t alpha)
{
    static uint16_t lastValue = 0;
    uint32_t term1, term2;
    
    term1 = (uint32_t)alpha * sample;        
    term2 = (uint32_t)(255 - alpha) * lastValue;
    
    /* EWMA formula with rounding: value = (alpha * sample + (255 - alpha) * value) / 256 */
    lastValue = (uint16_t)(((term1 + term2) + 128) >> 8);

    /* + 128 = rouding error */

    return lastValue;
}
