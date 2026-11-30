/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b_tent.c
* Description: Source file of the whole-program case nc_dup_tentative.
********************************************************************************
*/

/* A tentative definition of state — it becomes an external definition at the end
   of this file, giving a second definition of the object. */
extern int state;   //@ R088 R207
int state;                                  //@ R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int btent_first(void);   //@ R088 R207
int btent_second(void);   //@ R088 R207

int btent_first(void)                       //@ R207
{
    return state;
}

int btent_second(void)                      //@ R207
{
    return state + 1;
}
