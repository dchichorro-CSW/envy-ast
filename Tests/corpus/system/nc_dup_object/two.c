/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.c
* Description: Source file of the whole-program case nc_dup_object.
********************************************************************************
*/

/* The second definition of shared_config — the duplicate that Rule 8.6 forbids. */
extern int shared_config;   //@ R088 R207
int shared_config = 2;                      //@ R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int two_first(void);   //@ R088 R207
int two_second(void);   //@ R088 R207

int two_first(void)                         //@ R207
{
    return shared_config;
}

int two_second(void)                        //@ R207
{
    return shared_config + 1;
}
