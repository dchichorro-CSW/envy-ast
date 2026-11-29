/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_main_return_no_value_c99.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

//@std c99
/* R018 non-compliant (Rule 17.4): a return with no value in a C99 main. From C99 on,
   reaching the end of main returns zero and Rule 17.4 excuses that; it excuses nothing
   else, and a return with no value is a constraint violation in a function that returns
   int besides. */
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
