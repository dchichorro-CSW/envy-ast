/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: solo.c
* Description: Source file of the whole-program case c_align_single.
********************************************************************************
*/

/* R039 compliant: the declarations of this object state the same alignment, so there
   is nothing for 8.15 to find inconsistent. The declaration is what Rule 8.4 asks for
   at a definition.

   The object has internal linkage and is read from two functions, which keeps 8.7,
   8.9 and 2.8 quiet: an unreferenced object, or one only one function touches, is a
   finding for those rules and would drown out what this fixture is about. */
static _Alignas(16) int lone;               //@ R207
static _Alignas(16) int lone = 0;           //@ R207

int solo_first(void);   //@ R088 R207
int solo_second(void);   //@ R088 R207

int solo_first(void)                        //@ R207
{
    return lone;
}

int solo_second(void)                       //@ R207
{
    return lone + 1;
}
