/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_errno_main_after_a_call.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.8 (R181).
********************************************************************************
*/

/* R181 (22.8) non-compliant: errno is zero when the program starts, but main has called a
   Standard Library function before the conversion, and any of them may set errno. The
   exception reaches only up to main's first call. */

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[])
{
    size_t  length = 0U;
    int64_t value  = 0;

    if (argc < 2)
    {
        return 2;
    }

    length = strlen(argv[1]);
    value  = strtoll(argv[1], NULL, 10);        //@ R181

    return ((errno != 0) || (length == 0U) || (value < 0)) ? 1 : 0;
}
