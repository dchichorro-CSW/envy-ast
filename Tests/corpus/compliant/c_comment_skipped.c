/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_comment_skipped.c
* Description: Compliant case for MISRA C:2025 Rules 3.1 and 3.2 (R059, R060).
********************************************************************************
*/

/* R059 R060 compliant: comments in excluded regions that open nothing and continue
   nothing -- the exceptions the rule grants hold there as they hold in live code. */
#include <stdint.h>

#if 0
/* a plain excluded comment */
#endif

#ifdef CS_NEVER_DEFINED
// a URI's slashes are permitted: https://example.org/rule/3.1
#endif

#if 1
#else
// a line comment may hold further // double slashes
#endif

static int32_t skipped(void);
static int32_t skipped(void)
{
    return 0;
}
