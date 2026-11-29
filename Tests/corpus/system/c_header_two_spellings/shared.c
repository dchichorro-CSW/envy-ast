/* The single definition. */
#include "sub/shared.h"

int shared_get(int value)   //@ R207 R207
{
    return value;
}
