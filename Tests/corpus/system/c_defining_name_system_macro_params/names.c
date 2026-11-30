/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: names.c
* Description: Source file of the whole-program case c_defining_name_system_macro_params.
********************************************************************************
*/

/* Rules 5.8 and 5.9 (R070, R071) compliant: 'count' has internal linkage and 'data'
   external linkage here, and a vendor header's macros write parameters with those names
   -- of a function type and of a prototype in names.h, and of a definition here -- and a
   local named 'count'. The names are spelled in the system header, so they are the
   library's, as everything a system header's macro spells is: since 2026-10-18 a
   parameter or a local is compared only where the project wrote its name, and Rule 5.3
   (R065) no longer takes the definition's parameter or the local for one that hides the
   static. Until then each was reported. */

#include <stdint.h>
#include "names.h"

static int32_t count = 0;
int32_t        data  = 0;

VENDOR_HANDLER(handle)

int32_t use_names(callback_t callback)
{
    int32_t result = data;

    count++;
    VENDOR_DOUBLE(result);

    return callback(count, &data) + handle(result);
}

void reset_names(void)
{
    count = 0;
}
