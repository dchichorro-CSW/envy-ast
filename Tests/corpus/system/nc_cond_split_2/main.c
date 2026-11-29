/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.c
* Description: Source file of the whole-program case nc_cond_split_2.
********************************************************************************
*/

/* The other half of the split: the #endif belongs in guard.h, not here.
 *
 * R210 is expected at the include: a header cannot carry an include guard while
 * it also leaves a conditional open, which is the shape Rule 20.14 prevents. */
#include "guard.h"   //@ R210

int main(void)
{
    return 0;
}
#endif
