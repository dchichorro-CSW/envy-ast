/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_def_main.c
* Description: Compliant case for MISRA C:2025 Rule 8.4 (R042).
********************************************************************************
*/

/* R042 compliant: main is the rule's own exception — the environment calls it, so
   there is no interface for a declaration to keep in step with. */
#include <stddef.h>

int main(int argc, char** argv)
{
    /* The value returned is assigned to main's own int, which Rule 10.3 covers, so
       the truth value is converted deliberately rather than by the language. */
    return ((argc > 1) && (argv[1] != NULL)) ? 1 : 0;
}
