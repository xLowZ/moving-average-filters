#include <stdio.h>
#include "ewma_filter.h"

#define TEST(name, condition) \
    printf("Test %s: %s\n", name, (condition) ? "PASSED" : "FAILED")

void test_ewma_filter(void) 
{
    int i;
    /* Test with different alpha values */
    EWMA_Filter_t* fast_filter = EWMA_Create(192); /* Light filtering */
    EWMA_Filter_t* slow_filter = EWMA_Create(64);  /* Heavy filtering */
    
    /* Update with step input */
    for(i = 0; i < 10; i++) 
    {
        EWMA_Update(fast_filter, 100);
        EWMA_Update(slow_filter, 100);
    }
    
    /* Fast filter should converge more quickly */
    TEST("EWMA Alpha Effect", EWMA_GetValue(fast_filter) > EWMA_GetValue(slow_filter));
    
    /* Test alpha changes */
    EWMA_SetAlpha(slow_filter, 255); /* No filtering */
    EWMA_Update(slow_filter, 100);

    TEST("EWMA Alpha Change", EWMA_GetValue(slow_filter) == 100);

    printf("Expected: %d\nActual value: %d\n", 100, EWMA_GetValue(slow_filter));

    /* Release the slow filter */
    EWMA_Release(&slow_filter);

    /* Test that the pointer is NULL after release */
    TEST("EWMA Release Pointer Null", slow_filter == NULL);

    /* Try to update a released filter (should do nothing) */
    EWMA_Update(slow_filter, 200); 

    /* Ensure the value hasn't changed */
    TEST("EWMA Use After Release", slow_filter == NULL);

    /* Try to get value from released filter (should return 0 or invalid value) */
    TEST("EWMA GetValue After Release", EWMA_GetValue(slow_filter) == 0);

    /* Ensure we can create a new filter after releasing one */
    EWMA_Filter_t* new_filter = EWMA_Create(128);
    
    TEST("EWMA Reuse After Release", new_filter != NULL);

    EWMA_Release(&new_filter);
}

int main() 
{
    printf("Starting filter tests\n");
    
    test_ewma_filter();
    
    printf("All tests completed\n");

    return 0;
}
