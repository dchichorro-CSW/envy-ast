/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_macros_plain.c
* Description: Compliant C case: preprocessor macros plain.
********************************************************************************
*/

/* R138 / R139 / R144 / R149 compliant: ordinary macros — a name that is neither a
   keyword nor reserved, no definition removed, and no preprocessor operator. */
#define BUFFER_LIMIT      128
#define SCALE(value)      ((value) * 2)
#define IS_SET(bits, m)   (((bits) & (m)) != 0U)

static int scaled_limit(unsigned int bits); //@ R207 R207
static int scaled_limit(unsigned int bits)  //@ R207 R207
{
    int result = 0;                         //@ R207

    if (IS_SET(bits, 1U))
    {
        result = SCALE(2) + BUFFER_LIMIT;
    }

    return result;
}
