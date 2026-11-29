/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_errno_main_project_call.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.8 (R181).
********************************************************************************
*/

/* R181 (22.8) non-compliant: main calls a function of the project before the conversion, so
   errno is no longer known to hold the value the program started with. */

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

static void prepare(void);

int main(int argc, char* argv[])
{
    uint64_t value = 0U;

    prepare();

    value = strtoull((argc > 1) ? argv[1] : "0", NULL, 10); //@ R181

    return ((errno != 0) || (value == 0U)) ? 1 : 0;
}
