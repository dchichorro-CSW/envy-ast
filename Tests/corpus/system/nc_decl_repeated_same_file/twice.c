#include "twice.h"

int32_t g_twice = 1;

int32_t twice_function(int32_t value)
{
    return value + g_twice;
}
