/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stdlib_assert.c
* Description: Compliant case for MISRA C:2025 Rule 21.8 (R155).
********************************************************************************
*/

/* R155 compliant: the assert macro belongs to a standard header, and on some
   implementations it expands to a call to abort. The programmer did not write that
   identifier, so it must not be reported as a use of the termination functions. */
#include <assert.h>

static int checked_double(int value);       //@ R207 R207
static int checked_double(int value)        //@ R207 R207
{
    assert(value > 0);

    return value + value;
}
