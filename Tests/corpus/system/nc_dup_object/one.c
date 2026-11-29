/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.c
* Description: Source file of the whole-program case nc_dup_object.
********************************************************************************
*/

/* R040: this object is defined here and again in two.c — two external definitions
   of the same identifier. Reported at the first definition. */
extern int shared_config;   //@ R088 R207
int shared_config = 1;   //@ R040 R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int one_first(void);   //@ R088 R207
int one_second(void);   //@ R088 R207

int one_first(void)                         //@ R207
{
    return shared_config;
}

int one_second(void)                        //@ R207
{
    return shared_config + 1;
}
