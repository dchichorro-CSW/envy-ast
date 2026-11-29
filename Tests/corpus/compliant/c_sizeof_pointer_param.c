/* R043 compliant: a pointer parameter is not declared as an array, so sizeof of it
   (a pointer size) is exactly what is written and not flagged. */

#include <stddef.h>
static size_t pointer_size(const int *p); //@ R207
static size_t pointer_size(const int *p)  //@ R207
{
    return sizeof(p);
}
