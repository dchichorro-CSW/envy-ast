/* This unit expands neither accessor. Nothing here may be reported: both the type and
   the tag are named by macros the header defines. */
#include "regs.h"

static int untouched(void);   //@ R207

static int untouched(void)   //@ R207
{
    return 0;
}
