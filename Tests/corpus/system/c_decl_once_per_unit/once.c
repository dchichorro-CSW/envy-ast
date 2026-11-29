#include "api.h"

int32_t g_once        = 1;
int32_t g_alternative = 2;

int32_t once_function(int32_t value)
{
    return value + g_once + g_alternative;
}
