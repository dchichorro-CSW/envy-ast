#include "pair.h"

DEFINE_PAIR( g_pair_first, g_pair_second )        //@ R088

int32_t entry_a( void );                          //@ R088
int32_t entry_a( void )
{
    return g_pair_first + g_pair_second;
}
