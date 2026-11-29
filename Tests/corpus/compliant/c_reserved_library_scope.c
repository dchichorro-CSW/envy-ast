/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_reserved_library_scope.c
* Description: Compliant case for MISRA C:2025 Rule 5.10 (R072).
********************************************************************************
*/

/* R072 (5.10) compliant: names the library declares, used where the rule does not reach
   them. 'tm' is a tag there, and reserved only as a tag, so an object called 'tm'
   reuses nothing; a block-scope object called 'free' and a parameter called 'time'
   are not at file scope -- a parameter of a function type included, which Clang gives
   the translation unit as its context and which was reported until 2026-10-17. A member
   called 'fclose' is in its structure's name space, and an enumeration declared in a
   block-scope structure gives 'fputs' block scope.

   The parameter of notify_t was '_arg' until 2026-10-17, when the user took MISRA's
   reading of the underscore case, which has no scope, over the C Standard's file scope;
   it is reported now, and is in nc_reserved_underscore_parameters.c. */
#include <stdint.h>

static int32_t tm;

typedef int32_t (*timer_callback_t)(int32_t time);

typedef void (*notify_t)(int32_t arg);

struct stream_slot
{
    int32_t fclose;
};

static int32_t run(timer_callback_t callback);
static int32_t run(timer_callback_t callback)
{
    struct local_mode
    {
        enum { fputs } kind;
    };
    const struct local_mode mode = { fputs };
    const struct stream_slot slot = { 1 };
    const int32_t free = callback(tm) + slot.fclose + (int32_t)mode.kind;

    return free;
}
