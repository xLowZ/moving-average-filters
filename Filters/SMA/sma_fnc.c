/* ======================================================================== */
/*  =--- Includes ---= */
#include "sma_fnc.h"


/* ======================================================================== */
/*  =--- Defines ---= */

#ifdef ENABLE_GENERIC_WINDOW
    #define NEXT(pos, size) ((pos + 1) % size)  
    #define DIVIDE_ACC(acc, size) ((acc) / (size))
#else
    #define NEXT(pos, size) ((pos + 1) & (size - 1))  
    #define DIVIDE_ACC(acc, size) ((acc) >> FILTER_WINDOW_SHIFT)
#endif

/* ======================================================================== */
/*  =--- Moving Average Filter Function ---= */

uint16_t SMA_Filter(uint16_t sample)
{
    static uint16_t buffer[FILTER_WINDOW_SIZE] = {0};
    static acc_t    acc   = 0;
    static uint8_t  index = 0;

    acc -= buffer[index];
    buffer[index] = sample;
    acc += sample;
    
    index = NEXT(index, FILTER_WINDOW_SIZE);

    return DIVIDE_ACC(acc, FILTER_WINDOW_SIZE);
}
