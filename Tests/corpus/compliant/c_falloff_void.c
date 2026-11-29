/* R018 compliant: a void function may reach its end without a return. */
#include <stddef.h>

static void configure(int *p, int n);       //@ R207 R207
static void configure(int *p, int n)        //@ R207 R207
{
    if (p != NULL)
    {
        *p = n;
    }
}
