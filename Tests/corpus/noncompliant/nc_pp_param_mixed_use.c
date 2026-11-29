/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_param_mixed_use.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.12 (R146).
********************************************************************************
*/

/* R146 non-compliant: a parameter is used both as an operand of the stringizing or
   token-pasting operator and on its own (Rule 20.12) — an operand of those operators
   is not macro-expanded first, while the same parameter used ordinarily is. R144
   also fires: the operators are used.

   THE MACROS ARE INVOKED, AND WITH A MACRO ARGUMENT, because that is the rule's own
   condition: the parameter must be one that is itself subject to further macro
   replacement. Until 2026-09-16 this file declared them and never called them, and
   the detector judged the replacement list alone — which reported MISRA's own
   compliant example, a macro of exactly this shape invoked with an ordinary
   identifier. c_pp_param_mixed_use.c holds that case.

   DECLARE_PAIR shows what the rule is protecting against: 'base' pasted is NOT
   expanded and yields NAME_low, while 'base' alone IS expanded and yields counter.
   One parameter, one argument, two different names.

   Neither trips R141 (20.7), and both absences are pinned here. DESCRIBE's trailing
   'name' stands beside a string literal, so the argument can only be one more string
   to concatenate -- there is no expression for an operator to bind into, and
   parentheses there would not even compile; it was reported as one until 2026-10-16,
   when the rule began to read project headers and Lua's `"" s` showed the shape.
   DECLARE_PAIR's parameter is a declarator, spelled with a typedef name because that
   is what Dir 4.6 asks for -- a shape Rule 20.7 reported until 2026-09-16. */
#include <stdint.h>

#define DESCRIBE(name)             #name " is " name             //@ R144 R146
#define DECLARE_PAIR(base)         int32_t base ## _low; int32_t base;  //@ R144 R146

#define TXT                        "value"
#define NAME                       counter

static const char* describe(void);
static const char* describe(void)
{
    return DESCRIBE(TXT);
}

static int32_t pair(void);
static int32_t pair(void)
{
    DECLARE_PAIR(NAME)

    NAME_low = 1;
    counter  = 2;

    return NAME_low + counter;
}

static const char* placeholder(void);
static const char* placeholder(void)
{
    return (pair() > 0) ? describe() : describe();
}
