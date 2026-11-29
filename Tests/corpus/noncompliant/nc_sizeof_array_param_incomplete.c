/* R043 non-compliant: an unsized array parameter is also adjusted to a pointer. */

#include <stddef.h>
static size_t length_of(char buf[]);
static size_t length_of(char buf[])   //@ R086
{
    return sizeof(buf);   //@ R043
}
