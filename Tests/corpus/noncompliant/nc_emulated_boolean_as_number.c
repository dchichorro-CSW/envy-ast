/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_emulated_boolean_as_number.c
* Description: Non-compliant case for MISRA C:2025 Rules 10.1 and 10.3 (R096, R098).
********************************************************************************
*/

/* R096/R098 non-compliant: an emulated Boolean used as a number. Naming the project's
   Boolean typedef does not only silence findings — it also lets the rules see breaches
   that were invisible while the type read as plain unsigned. A truth value has two
   values and no arithmetic meaning, so ordering it, adding to it or storing a count in
   it are all Rule 10.1/10.3 breaches, exactly as they would be with _Bool.

   The companion compliant case is c_emulated_boolean.c. */

//@boolean-type bool_t

typedef unsigned char bool_t;

#define TRUE  ((bool_t)1)
#define FALSE ((bool_t)0)

static unsigned int score(bool_t ready, bool_t armed, unsigned int weight); //@ R207 R207
static unsigned int score(bool_t ready, bool_t armed, unsigned int weight) //@ R207 R207
{
    unsigned int total = 0U;                //@ R207
    bool_t       state = FALSE;

    /* A truth value is not a number: it cannot be ordered against another. */
    if (ready > armed)                  //@ R096 R096
    {
        total = total + 1U;
    }

    /* Nor multiplied by one. */
    total = total + (weight * ready);   //@ R096 R099

    /* A count is not a truth value. */
    state = (bool_t)weight;             //@ R100

    /* Assigning an unsigned value to an essentially Boolean object crosses categories. */
    state = TRUE;
    total = state;                      //@ R098

    return total;
}
