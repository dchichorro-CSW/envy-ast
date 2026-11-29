#include <stddef.h>

#include "handle.h"

int32_t handle_use(const union handle* value)
{
    const union handle* copy = value;

    return (copy != NULL) ? handle_read(copy) : 0;
}
