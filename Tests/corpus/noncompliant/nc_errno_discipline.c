/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_errno_discipline.c
* Description: Non-compliant case for R181, R182 and R183.
********************************************************************************
*/

/* R181 (22.8), R182 (22.9) and R183 (22.10). All three are about the discipline the
   Standard's own advice describes: clear errno, call, test errno — and only test it
   after a call that is required to set it.

   What is reported here is the case one function body settles on its own. A body that
   calls an errno-setting function and never mentions errno has certainly not cleared it
   beforehand nor tested it afterwards, whatever route control took; a body that tests
   errno while calling none of them is testing a value nothing it calls must have set.

   No other rule fires on these bodies. */

#include <errno.h>
#include <stdlib.h>

static long parse_without_errno(const char* text); //@ R207
static long parse_without_errno(const char* text) //@ R207
{
    /* Never cleared, never tested: both halves of the discipline are missing. */
    return strtol(text, NULL, 10);         //@ R181 R182
}

static int test_errno_after_nothing(int value); //@ R207 R207
static int test_errno_after_nothing(int value) //@ R207 R207
{
    int doubled = value * 2;                //@ R207

    /* Nothing this function calls is required to set errno. */
    if (errno != 0)                     //@ R183
    {
        doubled = 0;
    }

    return doubled;
}
