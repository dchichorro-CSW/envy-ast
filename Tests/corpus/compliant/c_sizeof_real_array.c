/* R043 compliant: sizeof of a genuine array object gives the array size — the rule
   applies only to parameters declared as arrays. */

#include <stddef.h>
static int table[5] = { 1, 2, 3, 4, 5 };    //@ R207

static size_t table_count(void);
static size_t table_count(void)
{
    return sizeof(table) / sizeof(table[0]);
}
