/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_incr_two_counters.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.3 (R118).
********************************************************************************
*/

/* R118 non-compliant: two increments in one full expression. Each is a side
   effect the other does not cause, and the order in which the two take effect is
   left to the compiler. The copy loop is the classic shape.

   The second loop's update clause holds two increments as well; the comma
   operator there is R045's concern, and the pointer it advances is not a loop
   counter, which is R028's. */
static void copy_bytes(char *dst, const char *src, int n); //@ R207
static void copy_bytes(char *dst, const char *src, int n) //@ R207
{
    char       *d = dst;
    const char *s = src;
    int         i;                          //@ R207

    for (i = 0; i < n; i++)
    {
        *d++ = *s++;   //@ R118
    }

    for (i = 0; i < n; i++, d++)   //@ R028 R045 R118
    {
        *d = '\0';
    }
}
