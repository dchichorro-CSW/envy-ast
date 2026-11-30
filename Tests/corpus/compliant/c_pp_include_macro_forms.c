/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_include_macro_forms.c
* Description: Compliant case for MISRA C:2025 Rule 20.3 (R137).
********************************************************************************
*/

/* R137 compliant: a header name that arrives through a macro and is one of the two
   permitted forms once the macro is replaced.

   A macro leaving '<' ... '>' behind is the angled form: how the tokens between are
   combined into one name is implementation-defined, which the C Standard says of that
   form, not undefined. One that leaves a single string literal is the quoted form,
   whether an object-like macro holds it or a function-like one makes it. A macro that
   expands to nothing after the name leaves the name alone. The first three were
   reported until 2026-10-16, when the shape of the expansion was judged by following a
   chain of one-token macros and nothing else. */
#define IM_ANGLED <stdint.h>
#include IM_ANGLED

#define IM_ANGLED_OF(leaf) <leaf.h>
#include IM_ANGLED_OF(stddef)

#define IM_QUOTED(path) #path                           //@ R144
#include IM_QUOTED(ppdir/pp_c_inner.h)

#define IM_NOTHING
#include <limits.h> IM_NOTHING

static Inner include_forms(Inner value);
static Inner include_forms(Inner value)
{
    return value + value;
}
