/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pointer_origin_redeclared.h
* Description: Companion header of c_pointer_origin_redeclared.c.
********************************************************************************
*/

/* The project's own header for c_pointer_origin_redeclared.c: it declares the pool the
   source file defines, and the constant end pointer every user of the pool compares
   against. */
#ifndef C_POINTER_ORIGIN_REDECLARED_H
#define C_POINTER_ORIGIN_REDECLARED_H

#include <stdint.h>

extern uint8_t g_pool[64];

static uint8_t* const g_pool_end = &g_pool[64];

#endif
