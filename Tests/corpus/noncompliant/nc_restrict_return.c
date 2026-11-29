/* R031 non-compliant: a function whose return type carries the restrict qualifier. */
#include "nc_restrict_return.h"

static int *restrict pool_base(void);   //@ R031 R207
static int *restrict pool_base(void)   //@ R031 R207
{
    return g_pool;
}
