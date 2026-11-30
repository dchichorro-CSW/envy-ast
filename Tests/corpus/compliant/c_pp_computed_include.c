/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_computed_include.c
* Description: Compliant case for MISRA C:2025 Rule 20.3 (R137).
********************************************************************************
*/

/* R137 compliant: the header name arrives through a macro, and what the macro leaves
   behind is a "filename" sequence -- which is one of the two forms Rule 20.3 permits.

   The rule applies AFTER macro replacement, which settles the pair:

     #define CONFIG_H  "config.h"
     #include CONFIG_H            -- compliant: a "filename" sequence
     #define BARE_NAME config.h
     #include BARE_NAME           -- non-compliant: bare tokens

   This project reported both until 2026-09-17, on the strength of the name having come
   from a macro at all. nc_pp_computed_include.c holds the form that is a finding. */
#define CHOSEN_HEADER "ppdir/pp_c_inner.h"
#include CHOSEN_HEADER

static Inner tripled(Inner value);
static Inner tripled(Inner value)
{
    return (value + value) + value;
}
