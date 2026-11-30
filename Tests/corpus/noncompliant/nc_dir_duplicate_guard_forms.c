/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_dir_duplicate_guard_forms.c
* Description: Non-compliant case for MISRA C:2025 Dir 4.10 (R210).
********************************************************************************
*/

/* R210 (Dir 4.10) non-compliant: three headers open with a guard another header has
   already defined, in the two forms a guard is written in and with a comment before it.
   Each is skipped whole the first time it is read, which Clang's own bookkeeping then
   cannot tell from a header with no guard at all -- so until 2026-10-17 each drew the
   message saying nothing stops it being included twice, the opposite of what happened.
   The finding names the header that took the guard. */
#include "ppdir/pp_dup_first.h"
#include "ppdir/pp_dup_defined.h"   //@ R210
#include "ppdir/pp_dup_commented.h"   //@ R210
#include "ppdir/pp_dup_second.h"   //@ R210

static FirstType tripled(FirstType value);
static FirstType tripled(FirstType value)
{
    return (value + value) + value;
}
