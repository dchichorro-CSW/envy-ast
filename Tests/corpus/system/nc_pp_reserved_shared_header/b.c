/* The second unit reading the same header. */
#include "reserved_shared.h"

static int32_t reserved_shared_b(void);
static int32_t reserved_shared_b(void)
{
    return (int32_t)SHARED_RESERVED_VALUE;
}
