#include "shared.h"

extern int bump_counter(void);   //@ R088 R207

int bump_counter(void)   //@ R207
{
    shared_counter = shared_counter + 1;
    return shared_counter;
}
