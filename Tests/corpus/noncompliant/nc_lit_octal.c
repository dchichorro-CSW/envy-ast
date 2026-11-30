/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_lit_octal.c
* Description: Non-compliant case for MISRA C:2025 Rule 7.1 (R076).
********************************************************************************
*/

/* R076 non-compliant: constants written in octal, which Rule 7.1 forbids — a leading
   zero silently changes the value of a literal that reads as decimal. */
static int mode_bits(void);                 //@ R207
static int mode_bits(void)                  //@ R207
{
    int owner = 0644;      //@ R076 R207
    int group = 040;       //@ R076 R207
    int other = 007;       //@ R076 R207

    return (owner + group) + other;
}

static int aligned_to(int value);           //@ R207 R207
static int aligned_to(int value)            //@ R207 R207
{
    return value + 010;    //@ R076
}
