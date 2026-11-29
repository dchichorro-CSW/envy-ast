#include "twice.h"
#include "before.h"

int32_t entry(void);                                //@ R088
int32_t entry(void)
{
    return twice_function(1) + g_twice + g_before;
}
