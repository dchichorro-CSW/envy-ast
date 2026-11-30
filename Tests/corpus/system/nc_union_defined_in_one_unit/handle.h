/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: handle.h
* Description: Header of the whole-program case nc_union_defined_in_one_unit.
********************************************************************************
*/

/* R133 (19.2): the project's header declares a union that one source file defines and
   the other only uses. The program defines the union, so it is reported once, at the
   definition in owner.c -- not at the keyword written here, nor at the ones user.c
   writes, although neither of those units can see the definition. Until 2026-10-16
   each unit decided this from its own code alone, and every keyword below and in
   user.c was reported as naming a union nothing defined. */
#ifndef NC_UNION_DEFINED_IN_ONE_UNIT_HANDLE_H
#define NC_UNION_DEFINED_IN_ONE_UNIT_HANDLE_H

#include <stdint.h>

union handle;

int32_t handle_read(const union handle* value);
int32_t handle_use(const union handle* value);

#endif
