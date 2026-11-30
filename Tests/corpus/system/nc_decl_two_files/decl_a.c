/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: decl_a.c
* Description: Source file of the whole-program case nc_decl_two_files.
********************************************************************************
*/

/* R041: shared is declared here and again in decl_b.c, instead of once in a
   shared header. Reported at the first declaration. */
extern int shared;   //@ R041 R088 R207

int use_a(void);   //@ R088 R207

int use_a(void)                             //@ R207
{
    return shared;
}
