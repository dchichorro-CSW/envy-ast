/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_lit_constants.c
* Description: Compliant case for MISRA C:2025 Rules 7.1, 7.2 and 7.3 (R076, R077, R078).
********************************************************************************
*/

/* R076 / R077 / R078 compliant: no octal form, every unsigned constant carries its
   suffix, and every suffix uses the uppercase letters. The single digit zero is
   strictly an octal constant but is the exception Rule 7.1 allows. */
static unsigned int all_bits(void);         //@ R207
static unsigned int all_bits(void)          //@ R207
{
    return 0xFFFFFFFFU;
}

static int limits(void);                    //@ R207
static int limits(void)                     //@ R207
{
    int zero     = 0;                       //@ R207
    int positive = 0x7FFFFFFF;              //@ R207
    int decimal  = 644;                     //@ R207

    return (zero + positive) + decimal;
}

static long wide(void);                     //@ R207
static long wide(void)                      //@ R207
{
    long total = 1L;                        //@ R207

    return total + 2L;
}

static double precise(void);
static double precise(void)
{
    return 4.5 + 1.0F;
}
