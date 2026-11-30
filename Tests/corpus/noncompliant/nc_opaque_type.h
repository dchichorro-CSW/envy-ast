/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_opaque_type.h
* Description: Companion header of nc_opaque_type.c.
********************************************************************************
*/

/* Companion header for nc_opaque_type.c — the definitions the unit can see. */
#ifndef NC_OPAQUE_TYPE_H
#define NC_OPAQUE_TYPE_H

#include <stdint.h>

struct Session
{
    uint32_t identifier;
    uint32_t flags;
};

struct Buffer
{
    uint8_t  bytes[8];
    uint32_t used;
};

struct Counter
{
    uint32_t value;
};

#endif
