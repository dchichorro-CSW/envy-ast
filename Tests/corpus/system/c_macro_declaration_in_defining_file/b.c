#include "pair_api.h"

int32_t entry_b( void );                          //@ R088
int32_t entry_b( void )
{
    return g_pair_first - g_pair_second;
}
