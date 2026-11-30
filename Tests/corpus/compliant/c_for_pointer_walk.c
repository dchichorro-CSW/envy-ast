/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_pointer_walk.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 compliant: a pointer loop counter, initialised, tested and advanced only
   by the for clauses — no counter is a plain integer. */
static int length(const char *s);           //@ R207
static int length(const char *s)            //@ R207
{
    const char *p;
    int         n = 0;                      //@ R207
    for (p = s; *p != '\0'; p++)
    {
        n = n + 1;
    }
    return n;
}
