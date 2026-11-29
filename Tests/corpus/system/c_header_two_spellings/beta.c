/* The same header, spelled so the path string differs. */
#include "sub/../sub/shared.h"

int beta_use(void);   //@ R088 R207

int beta_use(void)   //@ R207
{
    return shared_get(2);
}
