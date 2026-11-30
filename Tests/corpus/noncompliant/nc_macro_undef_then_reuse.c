/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_undef_then_reuse.c
* Description: Non-compliant C case: macro undef then reuse.
********************************************************************************
*/

/* A negative case for R066, which is why it sits here rather than in compliant/:
   the #undef it needs is itself a Rule 20.5 defect, so the file cannot be silent.

   Rule 5.4 compares a new macro's name against the macros *currently* defined and
   their parameters. #undef ends that, so reusing 'shift' — a parameter of a macro
   that no longer exists — is not this rule's concern. Only the R139 below is
   expected; an R066 here would be a false positive. */

#define TEMPORARY(shift)  (1U << (shift))

static int early(void);                     //@ R207
static int early(void)                      //@ R207
{
    return (int) TEMPORARY(3);
}

#undef  TEMPORARY         //@ R139
#define shift             3U

static int late(void);                      //@ R207
static int late(void)                       //@ R207
{
    return (int) shift;
}
