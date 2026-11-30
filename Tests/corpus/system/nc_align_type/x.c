/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: x.c
* Description: Source file of the whole-program case nc_align_type.
********************************************************************************
*/

/* Aligns val to the alignment of double; y.c aligns the same object to float —
   different alignment specifications for one external object. */
extern _Alignas(double) int val;   //@ R088 R207
_Alignas(double) int val;   //@ R039 R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int x_first(void);   //@ R088 R207
int x_second(void);   //@ R088 R207

int x_first(void)                           //@ R207
{
    return val;
}

int x_second(void)                          //@ R207
{
    return val + 1;
}
