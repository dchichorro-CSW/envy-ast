/* R158 non-compliant: includes the type-generic mathematics header, which
   Rule 21.11 advises against. The rule covers the inclusion only — its macros
   share names with those of the ordinary maths headers, which are not restricted. */
#include <tgmath.h>          //@ R158

static double magnitude(double value);
static double magnitude(double value)
{
    return (value < 0.0) ? -value : value;
}
