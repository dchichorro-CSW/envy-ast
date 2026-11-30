/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ess_relational_operands.c
* Description: Compliant case for MISRA C:2025 Rule 10.1 (R096).
********************************************************************************
*/

/* R096 compliant: ordering values of the same kind. Rule 10.1's objection to an
   enumeration or a character is that it is being used *as a number* -- in arithmetic, a
   bitwise operation or a shift. Comparing two enumerated values, or two characters, is
   not that: it orders things of one kind against each other, and the standard gives both
   forms as compliant.

   The enumerated comparison is the shape a reviewer rejected in a vendor clock
   driver (a frequency divider checked against its permitted minimum). Folding the
   relational operators in with the arithmetic ones made every such comparison a finding,
   and there is no compliant form to move to -- an explicit cast to a number would then
   breach Rule 10.5 instead. */

typedef enum
{
    divider_1 = 0,
    divider_2 = 1,
    divider_4 = 2
} divider_t;

typedef struct
{
    divider_t divider;
    divider_t minimum;
} clock_config_t;

static unsigned int rank(const clock_config_t* config, char first, char last, float ratio); //@ R207
static unsigned int rank(const clock_config_t* config, char first, char last, float ratio) //@ R207
{
    unsigned int score = 0U;                //@ R207

    /* Two enumerated values of the same enumeration, ordered. */
    if (config->divider < config->minimum)
    {
        score = score + 1U;
    }

    if (config->divider >= divider_2)
    {
        score = score + 1U;
    }

    /* Two characters, ordered. */
    if (first <= last)
    {
        score = score + 1U;
    }

    /* Floating values compare fine; only the integer-requiring operators exclude them. */
    if (ratio > 0.0F)
    {
        score = score + 1U;
    }

    return score;
}
