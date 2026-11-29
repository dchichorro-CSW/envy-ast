/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: reader.c
* Description: Source file of the whole-program case c_decl_only_def.
********************************************************************************
*/

/* A second unit that uses the object. solo.c is where it is declared *and* defined,
   which is the arrangement 8.5 excludes from its count — so this file holds the only
   declaration 8.5 counts, and one declaring file is what the rule asks for.

   Without this file the object would have external linkage while only one unit ever
   touched it, which is Rule 8.7's finding rather than Rule 8.5's. */
extern int local_global;   //@ R088 R207

int reader_use(void);   //@ R088 R207

int reader_use(void)                        //@ R207
{
    return local_global;
}
