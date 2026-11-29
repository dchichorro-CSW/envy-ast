/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_child_unguarded.h
* Description: Header included by pp_parent.h.
********************************************************************************
*/

/* Support file for nc_dir_transitive_guard.c: an unguarded header reached only
   through another header, never included directly by the analysed file. */
#include <stdint.h>

typedef int64_t Deep;
