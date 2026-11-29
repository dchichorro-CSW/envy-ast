/* R210 non-compliant: the unguarded header is never named here — it is reached
   through pp_parent.h, which is itself guarded. The finding is attributed to the
   include directive that led to it, which is the line this file can act on. */
#include "ppdir/pp_parent.h"   //@ R210

static Deep tripled(Deep value);
static Deep tripled(Deep value)
{
    return (value + value) + value;
}
