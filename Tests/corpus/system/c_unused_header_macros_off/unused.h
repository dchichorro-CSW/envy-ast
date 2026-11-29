/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unused.h
* Description: Header of the whole-program case c_unused_header_macros_off.
********************************************************************************
*/

/* Macros nothing in the program uses -- each one a finding with --unused-header-macros,
   as nc_unused_header_macros shows, and none without it. */
#ifndef C_UNUSED_HEADER_MACROS_OFF_UNUSED_H
#define C_UNUSED_HEADER_MACROS_OFF_UNUSED_H

#include <stdint.h>

#define OFF_NEVER_USED 1U
#define OFF_NEVER_CALLED(x) ((x) + 1U)
#define OFF_ONLY_EXCLUDED 2U

#endif
