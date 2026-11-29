#include "shared.h"

int read_counter(void)   //@ R207
{
    return shared_counter;
}
