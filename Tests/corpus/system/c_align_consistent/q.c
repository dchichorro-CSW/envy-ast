/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: q.c
* Description: Source file of the whole-program case c_align_consistent.
********************************************************************************
*/

/* Declares the same object with the identical explicit alignment — consistent — and
   uses it, so the pair is referenced from two translation units and neither 8.7 nor
   2.8 has anything to say. */
extern _Alignas(16) int table[32];   //@ R088 R207

int q_first(void);   //@ R088 R207
int q_second(void);   //@ R088 R207

int q_first(void)                           //@ R207
{
    return table[0];
}

int q_second(void)                          //@ R207
{
    return table[1];
}
