/* R061 non-compliant: an octal or hexadecimal escape followed by another character
   rather than by a further escape or the end of the literal. How far the escape
   reaches then has to be inferred — '\x1f' is one character while '\x1g' is the two
   characters '\x1' and 'g', and how a multi-character constant becomes an integer is
   implementation-defined.

   These are the standard's own examples. */

#include "nc_escape_unterminated.h"

static void emit(void);
static void emit(void)
{
    const char *s1 = "\x41g";   //@ R061

    take(s1);
    take_char((char)'\141t');   //@ R061
}
