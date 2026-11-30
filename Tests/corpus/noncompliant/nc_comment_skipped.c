/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_comment_skipped.c
* Description: Non-compliant case for MISRA C:2025 Rules 3.1 and 3.2 (R059, R060).
********************************************************************************
*/

/* R059 R060 non-compliant: comments in regions the preprocessor is excluding.

   Comments are recognised in translation phase 3, before conditional inclusion has
   excluded anything, so a comment in excluded code is still a comment and both rules
   still apply -- and the danger 3.1 is about is at its plainest there. The last case is
   the shape: a block comment opened in excluded code and never closed swallows the
   #endif after it and a live declaration, up to the next terminator, and nothing in the
   build says so. The preprocessor never hands such a comment to a comment handler, so
   until 2026-10-16 none of these was read. */
#include <stdint.h>

#if 0
/* an excluded comment with a second /* opener */       //@ R059
#endif

#ifdef CS_NEVER_DEFINED
// an excluded line comment swallowing the line below //@ R060 \
   which is part of it
#endif

#if 1
#else
/* the branch not taken: // inside a block comment */   //@ R059
#endif

#if 0
/* opened in excluded code and never closed there
#endif
static int32_t cs_swallowed;
/* this opener sits inside the first comment, whose terminator is here */ //@ R059
#endif

static int32_t skipped(void);
static int32_t skipped(void)
{
    return 0;
}
