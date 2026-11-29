#include "api3.h"

/* The header has already declared both of these in this unit. */
int32_t calc3(int32_t x);   //@ R041 R088
extern int32_t g_count3;    //@ R041 R088

int32_t g_count3 = 0;

int32_t calc3(int32_t x)
{
    g_count3 = g_count3 + 1;

    return x + 1;
}
