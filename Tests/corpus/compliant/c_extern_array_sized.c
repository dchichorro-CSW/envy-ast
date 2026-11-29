/* R035 compliant: the external array declaration states its size. */
#include "c_extern_array_sized.h"

static int first(void);   //@ R207
static int first(void)   //@ R207
{
    return lookup[0];
}
