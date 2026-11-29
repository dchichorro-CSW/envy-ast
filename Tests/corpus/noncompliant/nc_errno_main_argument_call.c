/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_errno_main_argument_call.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.8 (R181).
********************************************************************************
*/

/* R181 (22.8) non-compliant: the conversion is main's first call as written, but its own
   argument is a call, which runs first -- and a function of the project may do anything to
   errno. */

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

static const char* chosen_argument(int32_t count, char* arguments[]);

int main(int argc, char* argv[])
{
    const int64_t value = strtoll(chosen_argument(argc, argv), NULL, 10); //@ R181

    return ((errno != 0) || (value < 0)) ? 1 : 0;
}
