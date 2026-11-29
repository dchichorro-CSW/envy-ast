#include "api.h"

static uint32_t helper(uint32_t n);   //@ R071
static uint32_t helper(uint32_t n)    //@ R071
{
    return n + 1U;
}

uint32_t api_front(uint32_t n)
{
    return helper(n);
}
