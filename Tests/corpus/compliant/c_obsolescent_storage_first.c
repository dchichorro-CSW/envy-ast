/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_obsolescent_storage_first.c
* Description: Compliant case for MISRA C:2025 Rule 1.5 (R050).
********************************************************************************
*/

/* R050 (1.5) compliant: the storage-class specifier written first, before a typedef
   name as before a keyword -- and a declaration that begins with an identifier which is
   not its type's name, a macro that expands to nothing, is not read as the obsolescent
   placement either. */
#include <stdint.h>

#define EXPORTED

static int32_t       s_first  = 0;
static const int32_t s_second = 1;
EXPORTED static uint8_t s_table[4];

static int32_t sum(void);
static int32_t sum(void)
{
    return s_first + s_second + (int32_t)s_table[0];
}
