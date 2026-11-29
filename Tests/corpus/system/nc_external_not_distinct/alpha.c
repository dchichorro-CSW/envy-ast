/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: alpha.c
* Description: Source file of the whole-program case nc_external_not_distinct.
********************************************************************************
*/

/* R063: two objects with external linkage whose names agree for the first 31
   characters — as many as a C99 implementation is obliged to treat as significant.
   Each file compiles alone; only the whole program shows that the linker may be
   handed what it takes for one symbol.

   The finding is reported against the *later* of the two names — the first is not at
   fault by itself — and at that name's earliest declaration anywhere in the program.
   Both files reference both objects, so neither is left with external linkage that
   only one unit uses; that puts '..._scaled''s earliest declaration in this file, and
   the marker with it. */

/*      1234567890123456789012345678901 <- 31   */
extern int sensor_reading_from_the_forward_raw;   //@ R088 R207
int        sensor_reading_from_the_forward_raw = 1; //@ R207

extern int sensor_reading_from_the_forward_scaled;   //@ R063 R088 R207

extern int alpha_value(void);   //@ R088 R207

int alpha_value(void)                       //@ R207
{
    return sensor_reading_from_the_forward_raw + sensor_reading_from_the_forward_scaled;
}
