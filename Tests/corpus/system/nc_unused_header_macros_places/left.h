/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: left.h
* Description: Header of the whole-program case nc_unused_header_macros_places.
********************************************************************************
*/

/* One of the two headers defining TWICE_DEFINED. */
#ifndef NC_UNUSED_HEADER_MACROS_LEFT_H
#define NC_UNUSED_HEADER_MACROS_LEFT_H

#include <stdint.h>

#define TWICE_DEFINED 1U                                //@ R055
#define PARAMETER_NAME 2U                               //@ R055
#define TAKE_ONE(PARAMETER_NAME) ((PARAMETER_NAME) + 1U)

#endif
