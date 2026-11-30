/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ctype_constant.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.13 (R160).
********************************************************************************
*/

/* R160 (21.13) non-compliant: a value the program states outright, handed to a character
   function, that is neither representable as an unsigned char nor the end-of-file value. A
   test of the argument's type reaches none of these -- each is an int constant, or a const
   object with a constant initialiser -- and until 2026-10-16 none was reported.

   Rule 10.3 has its own say where a character or an unsigned value meets the int parameter,
   so R098 rides along on those lines. */

#include <ctype.h>
#include <stdint.h>

enum code_limits
{
    CODE_LIMIT = 300
};

static int32_t classify_constants(void);
static int32_t classify_constants(void)
{
    const int32_t too_large = 512;
    int32_t       count     = 0;

    count += isalnum(300);                  //@ R160
    count += isdigit(-5);                   //@ R160
    count += toupper(too_large);            //@ R160
    count += isspace(0x1FFU);               //@ R098 R160
    count += isxdigit(CODE_LIMIT);          //@ R098 R160

    return count;
}
