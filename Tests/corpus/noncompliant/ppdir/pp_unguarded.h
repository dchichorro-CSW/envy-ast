/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pp_unguarded.h
* Description: Header included by nc_dir_include_guard.c.
********************************************************************************
*/

/* Support file for nc_dir_include_guard.c: a header with nothing to stop it being
   included more than once. Not a test case itself — only .c files are registered. */
#include <stdint.h>

typedef int32_t Unguarded;
