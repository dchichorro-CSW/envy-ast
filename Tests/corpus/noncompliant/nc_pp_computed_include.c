/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_computed_include.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.3 (R137).
********************************************************************************
*/

/* R137 non-compliant: after macro replacement the directive is followed by TWO string
   literals rather than by a header name, and the implementation is left to glue them
   together in a way of its own choosing.

   The rule applies AFTER macro replacement, which its amplification says in one line, so
   a macro leaving a proper "filename" behind is compliant and lives in
   c_pp_computed_include.c. MISRA's own example list carries both forms and marks only
   this kind.

   Its third form -- a macro leaving BARE tokens, `#define FILENAME file2.h` -- is in
   nc_pp_include_form.c. The pinned Clang rejects that directive outright with "expected
   \"FILENAME\" or <FILENAME>", so no inclusion callback ever runs; since 2026-10-16 the
   refusal itself is read on the diagnostic surface, and so is the warning Clang gives
   about the second literal here. */
#include <stdint.h>

#define INNER_DIR  "ppdir/"
#define INNER_LEAF "pp_inner.h"
#include INNER_DIR INNER_LEAF   //@ R137

/* The body names nothing from the header on purpose: the pinned Clang does not search
   for a concatenated name -- it looks for "ppdir/" and stops -- so the inclusion fails
   even though the directive is exactly the construct under test. Such a line may not
   compile at all. */
static int32_t tripled(int32_t value);
static int32_t tripled(int32_t value)
{
    return (value + value) + value;
}
