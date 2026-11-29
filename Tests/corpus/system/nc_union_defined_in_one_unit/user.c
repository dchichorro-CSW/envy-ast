/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.c
* Description: Source file of the whole-program case nc_union_defined_in_one_unit.
********************************************************************************
*/

#include <stddef.h>

#include "handle.h"

int32_t handle_use(const union handle* value)
{
    const union handle* copy = value;

    return (copy != NULL) ? handle_read(copy) : 0;
}
