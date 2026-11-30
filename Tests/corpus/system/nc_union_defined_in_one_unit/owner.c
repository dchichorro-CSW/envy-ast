/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: owner.c
* Description: Source file of the whole-program case nc_union_defined_in_one_unit.
********************************************************************************
*/

#include "handle.h"

union handle                                  //@ R133
{
    int32_t integer;
    float   real;
};

int32_t handle_read(const union handle* value)
{
    return value->integer;
}
