/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_obsolescent_storage_typedef.c
* Description: Non-compliant case for MISRA C:2025 Rule 1.5 (R050).
********************************************************************************
*/

/* R050 (1.5) non-compliant: a storage-class specifier written after the typedef name
   that begins the declaration. Writing the storage class anywhere but first is among the
   features the Standard has announced as obsolescent, and in code that follows Dir 4.6
   -- every type a typedef -- this is the form the placement takes. Until 2026-10-17 a
   declaration beginning with an identifier was passed over whatever the identifier was. */
#include <stdint.h>

int32_t static s_first = 0;                 //@ R050
int32_t const static s_second = 1;          //@ R050
uint8_t extern g_table[4];                  //@ R050 R088

int32_t static sum(void);                   //@ R050
int32_t static sum(void)                    //@ R050
{
    return s_first + s_second + (int32_t)g_table[0];
}
