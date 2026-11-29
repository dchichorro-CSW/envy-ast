/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_basic_numeric_width_names.c
* Description: Compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) compliant: the convention names a project already has, kept the way the
   directive allows -- each defined in terms of a <stdint.h> type that states its width
   and signedness, so the name is the further abstraction the directive's example calls
   compliant. Written in a basic type they are reported, since 2026-10-17
   (nc_basic_numeric_convention_names.c, nc_basic_numeric_project_bytes.c,
   nc_basic_numeric_signed_words.c). */
#include <stdint.h>

typedef uint8_t  BYTE;
typedef uint32_t DWORD;
typedef uint8_t  lu_byte;
typedef uint8_t  etByte;
typedef uint16_t UWORD;
typedef int8_t   SBYTE;

static BYTE    s_byte;
static DWORD   s_dword;
static lu_byte s_lu;
static etByte  s_et;
static UWORD   s_uword;
static SBYTE   s_sbyte;

static int32_t total(void);
static int32_t total(void)
{
    return (int32_t)s_byte + (int32_t)s_dword + (int32_t)s_lu + (int32_t)s_et +
           (int32_t)s_uword + (int32_t)s_sbyte;
}
