/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a_real.c
* Description: Source file of the whole-program case nc_dup_tentative.
********************************************************************************
*/

/* R040: a real definition of state here, and a tentative definition in b_tent.c.
   A tentative definition becomes an external definition, so this is two. */
extern int state;   //@ R088 R207
int state = 5;   //@ R040 R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int areal_first(void);   //@ R088 R207
int areal_second(void);   //@ R088 R207

int areal_first(void)                       //@ R207
{
    return state;
}

int areal_second(void)                      //@ R207
{
    return state + 1;
}
