/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: decl_b.c
* Description: Source file of the whole-program case nc_decl_two_files.
********************************************************************************
*/

/* A second, separate declaration of shared — the scattering 8.5 forbids. */
extern int shared;   //@ R088 R207

int use_b(void);   //@ R088 R207

int use_b(void)                             //@ R207
{
    return shared;
}
