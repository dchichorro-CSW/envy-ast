/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.h
* Description: Header of the whole-program case nc_unused_header_macros.
********************************************************************************
*/

/* Read by both units; each place is one finding however many units read it. */
#ifndef NC_UNUSED_HEADER_MACROS_SHARED_H
#define NC_UNUSED_HEADER_MACROS_SHARED_H

#include <stdint.h>

#define SHARED_NEVER_USED 1U                            //@ R055
#define SHARED_NEVER_CALLED(x) ((x) + 1U)               //@ R055
#define SHARED_ONLY_EXCLUDED 2U                         //@ R055
#define SHARED_ONLY_IN_A_COMMENT 3U                     //@ R055
#define SHARED_USED_BY_B 4U
#define SHARED_REMOVED_BY_B 5U

#endif
