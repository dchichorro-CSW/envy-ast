/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_emulated_boolean.c
* Description: Compliant case for MISRA C:2025 Rules 14.4, 10.1 and 10.3 (R030, R096, R098).
********************************************************************************
*/

/* R030/R096/R098 compliant: a project that emulates a Boolean type, with the analyser
   told which typedef that is. C90 has no Boolean type and C99's 'bool' is a <stdbool.h>
   macro rather than a keyword, so a bare-metal project defines its own -- and nothing in
   the source marks the typedef as meaning truth rather than a small number. Told the
   name, the essential type model treats it as essentially Boolean, and the code below is
   as compliant as the same code written with _Bool.

   Without that setting every line here is a finding: the array element read as a truth
   value breaches 14.4, the assignment from a comparison crosses categories under 10.3,
   and TRUE used as a Boolean is just an unsigned constant. That is the shape a vendor
   driver showed under review, where the tool manufactured findings rather than losing them. */

//@boolean-type bool_t

typedef unsigned char bool_t;

#define TRUE  ((bool_t)1)
#define FALSE ((bool_t)0)

static bool_t s_ready_arr[2] = { FALSE, FALSE };

static bool_t is_ready(unsigned int channel); //@ R207
static bool_t is_ready(unsigned int channel) //@ R207
{
    bool_t       result = FALSE;
    unsigned int count  = 0U;               //@ R207

    /* An emulated Boolean is a truth value, so it may control a statement (14.4). */
    if (s_ready_arr[channel])
    {
        count = count + 1U;
    }

    /* A comparison is essentially Boolean, and so is the object it is assigned to. */
    result = (count > 0U);

    /* Both operands of a logical operator are essentially Boolean. */
    if (result && s_ready_arr[0])
    {
        result = TRUE;
    }

    /* Negation applies to a truth value. */
    if (!result)
    {
        result = FALSE;
    }

    return result;
}
