/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: y.c
* Description: Source file of the whole-program case nc_align_type.
********************************************************************************
*/

/* Aligns the same external object to a different type than x.c does. */
extern _Alignas(float) int val;   //@ R088 R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int y_first(void);   //@ R088 R207
int y_second(void);   //@ R088 R207

int y_first(void)                           //@ R207
{
    return val;
}

int y_second(void)                          //@ R207
{
    return val + 1;
}
