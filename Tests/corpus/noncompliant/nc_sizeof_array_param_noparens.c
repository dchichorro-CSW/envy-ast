/* R043 non-compliant: the sizeof-without-parentheses form on an array parameter. */

#include <stddef.h>
static size_t bytes_of(long items[8]);
static size_t bytes_of(long items[8])   //@ R086
{
    return sizeof items;   //@ R043 R114
}
