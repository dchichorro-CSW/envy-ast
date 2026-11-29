/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: names.c
* Description: Source file of the whole-program case nc_defining_name_system_macro_params.
********************************************************************************
*/

/* The names defined with linkage that names.h reuses, and a local named 'data' that a
   vendor macro declares with the name this file gives it -- reported under Rule 5.8 and,
   as it hides the external 'data', under Rule 5.3 (R065). */

#include <stdint.h>
#include "names.h"

static int32_t count = 0;
int32_t        data  = 0;

int32_t use_names(callback_t callback)
{
    int32_t result = count;

    count++;
    VENDOR_DOUBLE_NAMED(data, result);          //@ R065 R070

    return callback(result, &data);
}

int32_t call_handler(handler_t handler)
{
    return handler(&data);
}

void reset_names(void)
{
    count = 0;
}
