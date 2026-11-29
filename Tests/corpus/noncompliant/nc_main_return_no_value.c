/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_main_return_no_value.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 non-compliant (Rule 17.4): the exception for main covers reaching the end of its body
   from C99 on and nothing else -- a return with no value in main is non-compliant in every
   edition. */
#include <stdint.h>

extern int32_t work(void);           //@ R088

int main(void)                       //@ R018
{
    if (work() != 0)
    {
        return;
    }
    return 0;
}
