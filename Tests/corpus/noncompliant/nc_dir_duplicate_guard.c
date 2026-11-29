/* R210 non-compliant: two headers guard themselves with the same identifier, which
   Dir 4.10 forbids — the second is skipped in its entirety, so its declarations go
   missing with nothing to report it. Only the first header's type is usable here,
   which is the point. */
#include "ppdir/pp_dup_first.h"
#include "ppdir/pp_dup_second.h"   //@ R210

static FirstType doubled(FirstType value);
static FirstType doubled(FirstType value)
{
    return value + value;
}
