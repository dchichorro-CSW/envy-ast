/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_errno_main_first_call.c
* Description: Compliant case for MISRA C:2025 Rule 22.8 (R181).
********************************************************************************
*/

/* R181 (22.8) compliant by the rule's exception: errno is known to be zero. The C Standard
   gives it the value zero when the program starts, and nothing in main has been called before
   the conversion -- a test of argc calls nothing. Reported until the review of 2026-10-16,
   when main was read like any other function. */

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

int main(int argc, char* argv[])
{
    int64_t value = 0;

    if (argc < 2)
    {
        return 2;
    }

    value = strtoll(argv[1], NULL, 10);

    return ((errno != 0) || (value < 0)) ? 1 : 0;
}
