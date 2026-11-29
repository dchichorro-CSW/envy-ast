/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: v2.c
* Description: Source file of the whole-program case nc_align_value.
********************************************************************************
*/

/* Declares the same external object with a different explicit alignment. Each
   file compiles on its own; only comparing them reveals the inconsistency. */
extern _Alignas(8) int cache[8];   //@ R088 R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int vtwo_first(void);   //@ R088 R207
int vtwo_second(void);   //@ R088 R207

int vtwo_first(void)                        //@ R207
{
    return cache[1];
}

int vtwo_second(void)                       //@ R207
{
    return cache[1] + 1;
}
