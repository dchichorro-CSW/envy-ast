/* R043 non-compliant: sizeof of a parameter declared as an array — it is really a
   pointer, so this measures a pointer, not the array. */

#include <stddef.h>
static size_t count_elements(int a[4]);
static size_t count_elements(int a[4])   //@ R086
{
    return sizeof(a) / sizeof(int);   //@ R043
}
