/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_fenv_own_names.c
* Description: Compliant case for MISRA C:2025 Rule 21.12 (R159).
********************************************************************************
*/

/* R159 (21.12) compliant: the header is not included, and the names below are the
   program's own -- spelled exactly as names of the floating-point environment header are,
   which is the point: a type the program declares as fenv_t, a member and a parameter
   called fexcept_t, a macro of its own called FE_INEXACT, and a rounding type and macro of
   its own. The rule is about what the standard header provides, and a type or a macro is
   recognised by the header that declares it, never by its name. (Without the header these
   names are not reserved to the implementation, which is why they are the program's to
   use.)

   Rule 20.15 is another matter, and reports the macro: it forbids defining a macro the
   library clause describes whether or not the header is included, which the C Standard
   would allow -- a name that means two things is what the guideline is about. That half
   of 20.15 was a documented gap until 2026-10-16. Rule 5.10 says the same of the typedef:
   'fenv_t' is an identifier the library declares at file scope, and the guideline forbids
   declaring one whether or not the header is included -- reported since 2026-10-17, when
   that list became complete. The member and the parameter are not at file scope. */

#include <stdint.h>

#define ROUNDING_MODE_NEAREST 0U
#define FE_INEXACT            0x20U   //@ R149

typedef uint32_t rounding_flags_t;
typedef uint32_t fenv_t;   //@ R072

struct status_word
{
    uint32_t fexcept_t;
    uint32_t mode;
    fenv_t   saved;
};

static uint32_t flags_of(const struct status_word* word);
static uint32_t flags_of(const struct status_word* word)
{
    const rounding_flags_t mode = ROUNDING_MODE_NEAREST;

    return word->fexcept_t | (word->mode & mode);
}

static fenv_t inexact_of(uint32_t fexcept_t);
static fenv_t inexact_of(uint32_t fexcept_t)
{
    return fexcept_t & FE_INEXACT;
}

static fenv_t saved_of(const struct status_word* word);
static fenv_t saved_of(const struct status_word* word)
{
    const fenv_t saved = word->saved;

    return saved;
}
