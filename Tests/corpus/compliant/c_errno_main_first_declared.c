/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_errno_main_first_declared.c
* Description: Compliant case for MISRA C:2025 Rule 22.8 (R181).
********************************************************************************
*/

/* R181 (22.8) compliant by the rule's exception: errno is known to be zero at the program's start,
   and the conversion in main's first declaration is the first call the program makes. */

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

int main(int argc, char* argv[])
{
    const uint64_t value = strtoull((argc > 1) ? argv[1] : "0", NULL, 16);

    return ((errno == 0) && ((value & 1U) != 0U)) ? 1 : 0;
}
