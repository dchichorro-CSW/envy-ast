//@std c99
/* R024 compliant (Rule 17.11): the rule applies to C11 alone -- the specifier it asks for is
   C11's -- so a C99 function that never returns is not told to use it. R024 reported eight
   such functions on the C99 reference builds until 2026-10-17. */
#include <stdlib.h>

static void stop(void);
static void stop(void)
{
    exit(1);                         //@ R155
}

static void run(void);
static void run(void)
{
    stop();
}
