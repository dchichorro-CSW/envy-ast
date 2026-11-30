/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: beta.c
* Description: Source file of the whole-program case c_external_distinct.
********************************************************************************
*/

/* The second name, and a use of the first. Note also that alpha.c declares and then
   defines its object: two declarations of one identifier, which Rule 5.1 must not
   mistake for two names a linker could confuse.

   Each unit reads the other's object, so both are genuinely shared and neither 8.7
   nor 8.9 has anything to say about their linkage. */
extern int engine_temp_scaled;   //@ R088 R207
int        engine_temp_scaled = 2;          //@ R207

extern int engine_temp_raw;   //@ R088 R207

extern int beta_value(void);   //@ R088 R207

int beta_value(void)                        //@ R207
{
    return engine_temp_scaled + engine_temp_raw;
}
