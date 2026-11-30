/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_basic_numeric_type.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) — objects declared with the basic numerical types.

   The width of a basic type is the implementation's choice, so nothing in the declaration
   says what range was meant and code that depends on that range changes meaning silently
   on another target.

   The question the detector asks is what was **written**, never what the type canonically
   is: uint32_t canonically *is* unsigned int, so canonicalising would report the very fix
   the directive asks for. */

#include <stdint.h>

static int      s_count;                    //@ R207
static unsigned s_flags;                    //@ R207
static long     s_ticks;                    //@ R207
static short    s_offset;                   //@ R207

/* signed char and unsigned char state signedness but not width, and are numerical. */
static unsigned char s_byte;                //@ R207
static signed char   s_delta;               //@ R207

/* A pointer or an array to a basic type is built from one just the same. */
static int   s_values[4];                   //@ R207
static long* s_cursor;                      //@ R207

struct Frame
{
    int      tag;                           //@ R207
    unsigned length;                        //@ R207
    uint8_t  version;
};

static int accumulate(int first, int second);   //@ R207 R207 R207
static int accumulate(int first, int second)    //@ R207 R207 R207
{
    return first + second + s_count;
}
