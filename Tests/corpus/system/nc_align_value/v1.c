/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: v1.c
* Description: Source file of the whole-program case nc_align_value.
********************************************************************************
*/

/* Aligns cache to 16; v2.c declares the same external object aligned to 8 — a
   different alignment for one object. The finding reports at the definition. */
extern _Alignas(16) int cache[8];   //@ R088 R207
_Alignas(16) int cache[8];   //@ R039 R207

/* Read from two functions in this unit and from the other one, so the object is
   genuinely shared: Rules 8.7, 8.9 and 2.8 all stay quiet and this fixture reports
   only the rule it exists for. */
int vone_first(void);   //@ R088 R207
int vone_second(void);   //@ R088 R207

int vone_first(void)                        //@ R207
{
    return cache[0];
}

int vone_second(void)                       //@ R207
{
    return cache[0] + 1;
}
