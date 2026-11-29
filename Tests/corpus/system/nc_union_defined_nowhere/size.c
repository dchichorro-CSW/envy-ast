#include <stddef.h>

#include "token.h"

int32_t token_size(void)
{
    const union token* nothing = NULL;        //@ R133

    return token_count(nothing);
}
