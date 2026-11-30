/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_union_keyword_use.c
* Description: Non-compliant case for MISRA C:2025 Rule 19.2 (R133).
********************************************************************************
*/

/* R133 (19.2) non-compliant: the union keyword written for a union this code does not
   define. The rule is about the keyword, and naming a vendor's union with it -- in a
   declaration, a parameter, sizeof -- uses a union as plainly as defining one
   does; so does declaring or naming a union that is defined nowhere in the unit. A
   project macro that writes the keyword is one finding, at the macro, however often it
   is expanded. Until 2026-10-16 only a definition was reported, so none of these was. */
#include <stddef.h>
#include <stdint.h>
#include "nc_union_keyword_use.h"

#define VENDOR_SIZE ((int32_t)sizeof(union vendor_value)) //@ R133

union handle;                                     //@ R133
typedef union handle handle_t;                    //@ R133
typedef union never_defined never_t;              //@ R133

static union vendor_value g_value;                //@ R133

static int32_t read_value(const union handle* h); //@ R133
static int32_t read_value(const union handle* h)  //@ R133
{
    int32_t size = (int32_t)sizeof(union vendor_value);           //@ R133

    size += VENDOR_SIZE;
    size += VENDOR_SIZE;
    size += (int32_t)g_value.integer;

    return (h != NULL) ? size : 0;
}
