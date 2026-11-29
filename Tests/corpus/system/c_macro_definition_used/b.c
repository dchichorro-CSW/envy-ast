#include "shared.h"

int32_t entry_b( void );                          //@ R088
int32_t entry_b( void )
{
    return g_macro_shared + 1;
}
