/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_basic_numeric_convention_digits.c
* Description: Compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) compliant: convention names that carry their width in figures as well
   -- 'BYTE8', 'WORD16', 'DWORD32', 'u16_word' -- which is the decidable part of the
   directive's first exception, and pointer and array typedefs built from a basic type,
   which name no specific-length type and are not asked about. */
#include <stddef.h>
#include <stdint.h>

typedef unsigned char  BYTE8;
typedef unsigned short WORD16;
typedef unsigned int   DWORD32;
typedef unsigned short u16_word;
typedef unsigned char *PBYTE;
typedef unsigned short WORD_PAIR[ 2 ];

static BYTE8     s_byte;
static WORD16    s_word;
static DWORD32   s_dword;
static u16_word  s_half;
static PBYTE     s_bytes;
static WORD_PAIR s_pair;

static int32_t total(void);
static int32_t total(void)
{
    return (int32_t)s_byte + (int32_t)s_word + (int32_t)s_dword + (int32_t)s_half +
           (int32_t)s_pair[ 0 ] + ((s_bytes == NULL) ? 1 : 0);
}
