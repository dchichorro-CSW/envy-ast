/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: file1.c
* Description: Source file of the whole-program case c_defining_name_unique.
********************************************************************************
*/

/* R070 / R071 compliant: the cases a looser reading of 5.8 and 5.9 would report.

   A name with no linkage may repeat as often as it likes — 'index' below is local to
   two different functions in two different files and clashes with nothing that has
   linkage. The standard's own example marks exactly this compliant.

   Each unit also reads the other's object, so the shared one is genuinely shared and
   Rules 8.7 and 8.9 stay out of the way. */

extern int total_count;   //@ R088 R207
extern int spare_count;   //@ R088 R207
extern void collect(void);   //@ R088

int total_count = 0;                        //@ R207

void collect(void)
{
    int index = 1;                          //@ R207

    total_count = index + spare_count;
}
