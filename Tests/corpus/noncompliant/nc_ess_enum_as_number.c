/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_enum_as_number.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.1 (R096).
********************************************************************************
*/

/* R096 non-compliant: an enumerated value used as a number, and a Boolean used as one.
   Rule 10.1 permits ordering two enumerated values (see c_ess_relational_operands.c) but
   not doing arithmetic on them: an enumeration's values are the ones it names, and
   adding, multiplying or stepping through them can produce a value it does not name.
   A Boolean is different again -- it has two values and ordering them is meaningless,
   so a Boolean is inappropriate for the relational operators too. */

typedef enum
{
    mode_idle = 0,
    mode_run  = 1,
    mode_stop = 2
} mode_t;

static unsigned int step(mode_t mode, _Bool ready, _Bool armed); //@ R207
static unsigned int step(mode_t mode, _Bool ready, _Bool armed) //@ R207
{
    mode_t       next  = mode_idle;
    unsigned int total = 0U;                //@ R207

    /* Arithmetic on an enumeration -- both operands are flagged, and casting the
       composite result to another category is Rule 10.8 on top (R103). */
    total = (unsigned int)(mode * mode_run);        //@ R096 R096 R103

    next = mode;
    next++;                                         //@ R096

    /* A bitwise operation on an enumeration, likewise. */
    total = total + (unsigned int)(mode & mode_stop);   //@ R096 R096 R103

    /* A Boolean ordered against another Boolean has no meaning. */
    if (ready > armed)                              //@ R096 R096
    {
        total = total + 1U;
    }

    /* Comparing two values of the same enumeration is fine, and must stay silent. */
    if (mode < next)
    {
        total = total + 1U;
    }

    return total;
}
