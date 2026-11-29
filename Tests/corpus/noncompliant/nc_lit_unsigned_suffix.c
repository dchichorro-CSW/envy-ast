/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_lit_unsigned_suffix.c
* Description: Non-compliant case for MISRA C:2025 Rule 7.2 (R077).
********************************************************************************
*/

/* R077 non-compliant: constants whose type is unsigned, written without the u or U
   suffix that Rule 7.2 requires — without it the type follows from the value and the
   implementation's integer widths, so the same literal can be signed on one target
   and unsigned on another. */
static unsigned int all_bits(void);         //@ R207
static unsigned int all_bits(void)          //@ R207
{
    return 0xFFFFFFFF;              //@ R077
}

static unsigned int high_bit(void);         //@ R207
static unsigned int high_bit(void)          //@ R207
{
    return 0x80000000;              //@ R077
}

static unsigned int top_byte(unsigned int value); //@ R207 R207
static unsigned int top_byte(unsigned int value) //@ R207 R207
{
    return value & 0xFF000000;      //@ R077
}

static unsigned long long wide_mask(void);  //@ R207
static unsigned long long wide_mask(void)   //@ R207
{
    return 0xFFFFFFFFFFFFFFFF;      //@ R077
}
