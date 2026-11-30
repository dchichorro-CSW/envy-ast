/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.c
* Description: Source file of the whole-program case nc_align_external.
********************************************************************************
*/

/* R039: this file aligns shared_buf to 16; b.c declares it without alignment.
   The finding is reported at the definition (here). */
extern _Alignas(16) int shared_buf[64];   //@ R088 R207
_Alignas(16) int shared_buf[64];   //@ R039 R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int a_first(void);   //@ R088 R207
int a_second(void);   //@ R088 R207

int a_first(void)                           //@ R207
{
    return shared_buf[0];
}

int a_second(void)                          //@ R207
{
    return shared_buf[0] + 1;
}
