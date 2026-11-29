/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_library_macro_names.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 non-compliant: macro names the Standard Library describes, defined and undefined.

   Rule 20.15 takes its names from Rule 5.10: those beginning with an underscore, and the
   macro names and file-scope identifiers of the library clause -- whether or not the
   header declaring one is included. The second half was a documented gap until
   2026-10-16; the first of these is the guideline's own example.

   Written in the main file; the rule is asked of every project header as well since
   2026-10-17, the user's decision. Nothing expands, tests or removes these macros
   afterwards, so Rule 2.5 reports each; taking over 'bool' is also Rule 1.5's
   obsolescent feature. */
#include <stdint.h>

#define errno my_errno                                  //@ R149 R055
#define assert(e) ((void)0)                             //@ R149 R055
#define offsetof(type, member) 0U                       //@ R149 R055
#define EXIT_SUCCESS 0                                  //@ R149 R055
#define bool uint8_t                                    //@ R149 R055 R050
#undef EOF                                              //@ R139 R149

static int32_t library_names(void);
static int32_t library_names(void)
{
    return 0;
}
