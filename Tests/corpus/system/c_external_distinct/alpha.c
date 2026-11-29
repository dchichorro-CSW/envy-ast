/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: alpha.c
* Description: Source file of the whole-program case c_external_distinct.
********************************************************************************
*/

/* R063 compliant: external names that separate well inside the 31 characters a C99
   implementation must honour. The pair below is the fix the rule asks for — the same
   distinction, made early enough that no toolchain can lose it. */

/*      1234567890123456789012345678901 <- 31 */
extern int engine_temp_raw;   //@ R088 R207
int        engine_temp_raw = 1;             //@ R207

extern int engine_temp_scaled;   //@ R088 R207

extern int alpha_value(void);   //@ R088 R207

int alpha_value(void)                       //@ R207
{
    return engine_temp_raw + engine_temp_scaled;
}
