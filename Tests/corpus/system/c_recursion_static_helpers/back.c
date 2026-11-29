#include "api.h"

static uint32_t helper(uint32_t n);
static uint32_t helper(uint32_t n)
{
    return api_front(n);
}

uint32_t api_back(uint32_t n)
{
    return helper(n);
}
