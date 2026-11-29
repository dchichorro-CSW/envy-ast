#include "counter.h"

DEFINE_COUNTER( g_macro_shared )                  //@ R088

int32_t entry_a( void );                          //@ R088
int32_t entry_a( void )
{
    return g_macro_shared;
}
