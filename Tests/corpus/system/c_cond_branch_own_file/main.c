/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.c
* Description: Source file of the whole-program case c_cond_branch_own_file.
********************************************************************************
*/

/* R148 compliant: headers read inside this file's conditionals, every branch of which
   is in the file of its own #if.

   An included header may use conditionals of its own as long as it closes them itself;
   and an #else after an #include belongs to the conditional written beside it. */
#include <stdint.h>

#define CO_ON 1

#if CO_ON
#include "complete.h"
#else
#endif

#ifdef CO_ON
#include "nested.h"
#elif 1
#endif

#if CO_ON
#if defined(CO_ON)
#include "complete.h"
#else
#endif
#endif

int main(void)
{
    return COMPLETE_VALUE + NESTED_VALUE;
}
