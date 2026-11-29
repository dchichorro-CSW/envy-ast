/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_mixed_category.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.4 (R099).
********************************************************************************
*/

/* R099 non-compliant: operators whose two operands belong to different essential type
   categories, which Rule 10.4 forbids — the result then turns on conversion rules that
   are easy to misjudge, a negative signed value becoming a very large unsigned one
   above all. */
static unsigned int mask_of(unsigned int bits, int offset, double scale); //@ R207 R207 R207
static unsigned int mask_of(unsigned int bits, int offset, double scale) //@ R207 R207 R207
{
    unsigned int result  = 0U;              //@ R207
    _Bool        greater = (_Bool)0;

    result = bits + 1U;

    greater = bits > offset;        //@ R099

    result = bits + 1;              //@ R099

    greater = scale > offset;       //@ R099

    return result;
}
