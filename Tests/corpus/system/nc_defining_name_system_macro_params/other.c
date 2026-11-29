/* A second unit, so that the program is whole: 'data' is read here as well. */

#include <stdint.h>
#include "names.h"

int32_t read_data(void)
{
    reset_names();

    return data;
}
