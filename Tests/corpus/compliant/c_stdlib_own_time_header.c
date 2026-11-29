/* R157 compliant: a project's own header that happens to be called time.h is not
   the standard header Rule 21.10 forbids — the directive has to resolve to a
   system header for the rule to apply. */
#include "time.h"

static Ticks doubled(Ticks value);
static Ticks doubled(Ticks value)
{
    return value + value;
}
