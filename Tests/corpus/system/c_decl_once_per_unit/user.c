#include "api.h"

static int32_t run(void);
static int32_t run(void)
{
    return once_function(3) + g_once + g_alternative;
}

int32_t entry(void);                                //@ R088
int32_t entry(void)
{
    return run();
}
