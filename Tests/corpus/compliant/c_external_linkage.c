/* R036 compliant: 'shared' has external linkage, so 8.8 does not apply — a
   non-static declaration of an external object is correct. */
#include "c_external_linkage.h"

int shared = 5;   //@ R207

static int total(void);   //@ R207
static int total(void)   //@ R207
{
    return shared;
}
