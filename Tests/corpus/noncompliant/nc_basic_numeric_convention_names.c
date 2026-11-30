/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_basic_numeric_convention_names.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) non-compliant: typedefs of basic numerical types named for a width by
   the Windows convention -- 'BYTE', 'WORD', 'DWORD', 'QWORD'. The convention is not the
   C Standard's, and none of these names states a width in figures or a signedness at
   all; until 2026-10-17 they were passed over, and the user decided that they are
   reported. c_basic_numeric_width_names.c is the compliant way to keep such a name. */
#include <stdint.h>

typedef unsigned char      BYTE;            //@ R207
typedef unsigned short     WORD;            //@ R207
typedef unsigned long      DWORD;           //@ R207
typedef unsigned long long QWORD;           //@ R207

static BYTE  s_byte;
static WORD  s_word;
static DWORD s_dword;
static QWORD s_qword;

static uint64_t total(void);
static uint64_t total(void)
{
    return (uint64_t)s_byte + (uint64_t)s_word + (uint64_t)s_dword + (uint64_t)s_qword;
}
