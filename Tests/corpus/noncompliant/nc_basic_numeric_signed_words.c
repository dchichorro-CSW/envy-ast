/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_basic_numeric_signed_words.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) non-compliant: convention names that state a signedness with a 'U' or
   an 'S' and a width only by convention -- 'UWORD', 'SBYTE', 'UBYTE', 'SWORD' -- and two
   whose last part names the convention after a part of their own, 'octet_byte_t' and
   'machine_word_t'. The sign is stated, the width is not, and the directive asks for
   both; reported since 2026-10-17, the user's decision. */
#include <stdint.h>

typedef unsigned short UWORD;               //@ R207
typedef signed char    SBYTE;               //@ R207
typedef unsigned char  UBYTE;               //@ R207
typedef signed short   SWORD;               //@ R207
typedef unsigned char  octet_byte_t;        //@ R207
typedef unsigned short machine_word_t;      //@ R207

static UWORD          s_uword;
static SBYTE          s_sbyte;
static UBYTE          s_ubyte;
static SWORD          s_sword;
static octet_byte_t   s_octet;
static machine_word_t s_machine;

static int32_t total(void);
static int32_t total(void)
{
    return (int32_t)s_uword + (int32_t)s_sbyte + (int32_t)s_ubyte + (int32_t)s_sword +
           (int32_t)s_octet + (int32_t)s_machine;
}
