//@std c99
/* R023 compliant (Rule 17.10): Rule 17.10 applies to C11 alone, so a C99 unit that writes
   the specifier on a function returning a value is not asked the question. */
#include <stdint.h>
#include <stdlib.h>

static _Noreturn int32_t halt(void);
static int32_t halt(void)
{
    abort();                           //@ R155
}
