#include "shared.h"

int shared_counter = 0;   //@ R207

int read_counter(void)   //@ R207
{
    return shared_counter;
}
