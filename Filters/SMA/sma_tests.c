#include <stdio.h>
#include "sma_filter.h"

#define TEST(name, condition) \
    printf("Test %s: %s\n", name, (condition) ? "PASSED" : "FAILED")

#define ADC_MAX ((1 << ADC_RES) - 1)

void test_sma_filter(void) 
{
    int i;
    /* Test initialization */
    SMA_Filter_t* filter = SMAF_Create();
    TEST("SMA Creation", filter != NULL);
    
    /* Test with constant input (should converge to that value) */
    for( i = 0; i < FILTER_WINDOW_SIZE * 2; i++) 
        SMAF_Update(filter, 100);

    TEST("SMA Constant Input", SMAF_GetValue(filter) == 100);
    
    /* Test reset functionality */
    SMAF_Reset(filter);
    TEST("SMA After Reset", SMAF_GetValue(filter) == 0);
    
    /* Test step response */
    for(i = 0; i < FILTER_WINDOW_SIZE; i++) 
        SMAF_Update(filter, 200);

    TEST("SMA Step Response", SMAF_GetValue(filter) == 200);

    SMAF_Release(&filter);
}

void test_sma_edge_cases(void) 
{
    int i;
    SMA_Filter_t* filter = SMAF_Create();
    
    /* Test null pointer handling */
    SMAF_Update(NULL, 100);
    TEST("SMA Null Filter Update", 1); /* Should not crash */
    
    /* Test max value */
    for(i = 0; i < FILTER_WINDOW_SIZE; i++) 
        SMAF_Update(filter, ADC_MAX); /* Max for uint16_t*/

    TEST("SMA Max Value", SMAF_GetValue(filter) == ADC_MAX);

    printf("Expected: %d\nActual value: %d\n", ADC_MAX, SMAF_GetValue(filter));

    SMAF_Release(&filter);
}

void test_sma_math(void) 
{
    int i, value, expected;
    int sum = 0;

    SMA_Filter_t* filter = SMAF_Create();
    
    /* Fill with known values */
    for(i = 0; i < FILTER_WINDOW_SIZE; i++) 
    {
        int value = i * 10;
        SMAF_Update(filter, value);
        sum += value;
    }
    
    /* Check if the average is correct */
    expected = sum / FILTER_WINDOW_SIZE;

    
    TEST("SMA Math Correctness", SMAF_GetValue(filter) == expected);

    printf("Expected: %d\nActual value: %d\n", expected, SMAF_GetValue(filter));

    SMAF_Release(&filter);
}

void test_sma_release(void)
{
    SMA_Filter_t* filter = SMAF_Create();
    
    /* Ensure filter is created */
    TEST("SMA Filter Created Before Release", filter != NULL);

    /* Release the filter */
    SMAF_Release(&filter);

    /* Test that the pointer is NULL after release */
    TEST("SMA Release Pointer Null", filter == NULL);

    /* Try to update a released filter (should do nothing) */
    SMAF_Update(filter, 200); 

    /* Ensure the value hasn't changed */
    TEST("SMA Use After Release", filter == NULL);

    /* Try to get value from released filter (should return 0) */
    TEST("SMA GetValue After Release", SMAF_GetValue(filter) == 0);

    /* Ensure we can create a new filter after releasing one */
    SMA_Filter_t* new_filter = SMAF_Create();
    TEST("SMA Reuse After Release", new_filter != NULL);

    SMAF_Release(&new_filter);
}

int main() 
{
    printf("Starting filter tests\n");
    
    test_sma_release();
    test_sma_filter();
    test_sma_edge_cases();
    test_sma_math();

    printf("All tests completed\n");
    
    return 0;
}
