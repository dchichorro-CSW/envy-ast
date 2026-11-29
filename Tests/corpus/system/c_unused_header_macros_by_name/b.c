/* The second unit, which never reads names.h. */
#include "tests.h"

#define NAMED_IN_B 2U

static int32_t by_name_b(void);
static int32_t by_name_b(void)
{
    return (int32_t)NAMED_IN_B + (int32_t)TESTS_VALUE;
}
