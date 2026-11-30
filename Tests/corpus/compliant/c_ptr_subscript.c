/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ptr_subscript.c
* Description: Compliant case for MISRA C:2025 Rule 18.4 (R125).
********************************************************************************
*/

/* R125 compliant: the forms the rule leaves alone. Subscripting is the preferred
   spelling and is never pointer arithmetic in the operator sense; increment and
   decrement are not among the four operators the rule names; and arithmetic
   between two integers is not pointer arithmetic however it is used afterwards.

   Subtracting one pointer from another is the rule's own exception — it yields a
   count of elements rather than an address. */
static long span(const unsigned char *first, const unsigned char *last, int n); //@ R207 R207 R207 R207
static long span(const unsigned char *first, const unsigned char *last, int n) //@ R207 R207 R207 R207
{
    unsigned char  a[10];                   //@ R207
    unsigned char *p = a;                   //@ R207
    int            i;                       //@ R207

    a[3]      = 0U;
    p[n]      = 0U;
    a[n + 1]  = 0U;

    p++;
    p--;
    ++p;

    i = n + 1;
    i -= 2;

    return (long)(last - first) + (long)i;
}
