#include "handler.h"

int32_t entry_b( int32_t x );                     //@ R088
int32_t entry_b( int32_t x )
{
    return x - 1;
}
