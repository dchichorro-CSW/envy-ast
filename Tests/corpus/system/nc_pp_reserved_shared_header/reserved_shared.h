/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: reserved_shared.h
* Description: Header of the whole-program case nc_pp_reserved_shared_header.
********************************************************************************
*/

/* Read by both units of the group. */
#ifndef __RESERVED_SHARED_H
#define __RESERVED_SHARED_H                             //@ R149

#include <stdint.h>

#define __weak_symbol __attribute__((weak))             //@ R149
#define FILENAME_MAX 260U                               //@ R149
#define SHARED_RESERVED_VALUE 1U

#endif
