/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_include_position_header.h
* Description: Companion header of nc_ppdir_include_position_header.c.
********************************************************************************
*/

/* Companion header for nc_ppdir_include_position_header.c. */
#ifndef NC_PPDIR_INCLUDE_POSITION_HEADER_H
#define NC_PPDIR_INCLUDE_POSITION_HEADER_H

#include <stdint.h>

/* Lua's lstate.h does this: a typedef some later header is said to need. */
typedef int32_t position_t;

#include <stddef.h>                                     //@ R135

extern int32_t position_count;

#include <limits.h>                                     //@ R135
#include <stdbool.h>                                    //@ R135

#endif
