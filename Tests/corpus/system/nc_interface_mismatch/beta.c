/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: beta.c
* Description: Source file of the whole-program case nc_interface_mismatch.
********************************************************************************
*/

/* R083: same basic type, different type name. width_t and height_t are both int, and
   the standard says spelling one where the other was declared still breaks the rule. */
#include "api.h"

width_t area(width_t w, width_t h)   //@ R083
{
    return w * h;
}

/* R083: the return type is spelled with a different name than the declaration uses.
   Real firmware does exactly this across two files -- startup code declares
   'extern int boot_main(void)' while the definition returns int32_t -- and
   because the two are in different translation units nothing diagnoses it. */
typedef int status_t;   //@ R207

status_t startup(void)   //@ R083 R207
{
    return 0;
}

/* Uses the object alpha.c defines, so it is shared between units and Rule 8.7 has
   nothing to say — this fixture is about Rule 8.3. */
int beta_limit(void);   //@ R088 R207

int beta_limit(void)   //@ R207
{
    return limit;
}
