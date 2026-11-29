/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_undef_before_define.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.5 (R055).
********************************************************************************
*/

/* R055 (2.5) non-compliant: an #undef counts as using a macro only where it removes a
   definition in force. The header included first removes two names nothing has defined
   yet, and this file removes a third the same way before defining it -- the shape of
   '#undef dirfd / #define dirfd(d) ...' -- so none of the three definitions below is
   expanded, tested or removed by anything. Until 2026-10-17 an #undef of a name counted
   whether or not it removed anything, and hid all three. The #undefs are Rule 20.5's
   (R139). */
#include <stdint.h>
#include "nc_macro_undef_before_define.h"

#define EARLY_LIMIT 4                    //@ R055
#define EARLY_SCALE( x ) ( ( x ) * 2 )   //@ R055

#undef LOCAL_REDEFINED                   //@ R139
#define LOCAL_REDEFINED 1                //@ R055

static int32_t unused_after_undef(void);
static int32_t unused_after_undef(void)
{
    return 0;
}
