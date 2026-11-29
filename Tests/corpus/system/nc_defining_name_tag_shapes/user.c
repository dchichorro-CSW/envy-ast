/* Calls both of tags.c's external functions, so that each is used beyond its own file. */
#include <stdint.h>
#include "tags.h"

static int32_t user_total(void);
static int32_t user_total(void)
{
    return tags_total() + tags_again();
}
