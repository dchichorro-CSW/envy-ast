/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_opaque_type.h
* Description: Companion header of c_opaque_type.c.
********************************************************************************
*/

/* Companion header for c_opaque_type.c. */
#ifndef C_OPAQUE_TYPE_H
#define C_OPAQUE_TYPE_H

#include <stdint.h>

/* Declared incomplete: this is the arrangement Dir 4.8 asks for. */
struct Session;

struct Buffer
{
    uint8_t  bytes[8];
    uint32_t used;
};

#endif
