/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: impl.c
* Description: Source file of the whole-program case c_single_def.
********************************************************************************
*/

/* R040 compliant: g_value is defined here once; user.c only declares it. */
extern int g_value;   //@ R088 R207
int g_value = 10;                           //@ R207
