/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_basic_numeric_project_bytes.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) non-compliant: a project's own byte names, as Lua and SQLite write them
   -- 'lu_byte', 'ls_byte', 'etByte' -- each a part of its name that names a width only by
   convention. Reported since 2026-10-17, the user's decision: a byte is a unit of
   storage, and the name says neither its width in figures nor, for two of the three,
   whether it is signed. */
#include <stdint.h>

typedef unsigned char lu_byte;              //@ R207
typedef signed char   ls_byte;              //@ R207
typedef unsigned char etByte;               //@ R207

static lu_byte s_lu;
static ls_byte s_ls;
static etByte  s_et;

static int32_t total(void);
static int32_t total(void)
{
    return (int32_t)s_lu + (int32_t)s_ls + (int32_t)s_et;
}
