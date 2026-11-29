/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_inappropriate_cast.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.5 (R100).
********************************************************************************
*/

/* R100 non-compliant: casts to an essential type category the value has no business
   reaching (Rule 10.5). Three shapes: a number cast to an enumeration, which can produce
   a value the enumeration does not name; an arbitrary number cast to a Boolean, which
   need not come out zero or one where the Boolean type is emulated; and a Boolean cast
   to something else, which is not a meaningful number, character or enumerator.

   The Boolean cases are written with _Bool: the essential type model recognises the
   language's own Boolean type, and a project's emulated Boolean typedef only by being
   told which typedef that is, which nothing here configures. */

typedef enum
{
    state_idle = 0,
    state_busy = 1
} state_t;

static unsigned int classify(unsigned int code, int level, _Bool flag); //@ R207 R207 R207
static unsigned int classify(unsigned int code, int level, _Bool flag) //@ R207 R207 R207
{
    state_t      state  = state_idle;
    _Bool        ready  = (_Bool)0;
    const int    zero   = 0;                //@ R207
    unsigned int result = 0U;               //@ R207
    char         letter = '\0';

    /* Anything but the enumeration's own type, cast to the enumeration. */
    state = (state_t)code;              //@ R100

    state = (state_t)level;             //@ R100

    /* A constant 0 or 1 may be cast to a Boolean; an arbitrary value may not. */
    ready = (_Bool)1;

    ready = (_Bool)code;                //@ R100

    /* The exception names three things and the value is only one of them: an INTEGER
       CONSTANT EXPRESSION with the value 0 or 1 and an essentially SIGNED or essentially
       UNSIGNED type. An enumeration constant of a named enumeration is essentially enum
       (Appendix D.6.2.1), so the exception cannot reach it -- and it evaluates to zero,
       which is how testing the value alone excused the very line MISRA illustrates the
       rule with. */
    ready = (_Bool)state_idle;          //@ R100

    /* And "integer constant expression" is the Standard's predicate rather than "can the
       compiler fold it": in C a const object is not one. */
    ready = (_Bool)zero;                //@ R100

    /* A truth value is not a number and not a character. */
    result = (unsigned int)flag;        //@ R100

    letter = (char)flag;                //@ R100

    /* Reading the Boolean as a truth value, and the enumeration and the character as
       numbers, is all compliant -- only the casts marked above are not. */
    if (ready)
    {
        result = result + 1U;
    }

    return result + (unsigned int)state + (unsigned int)letter;
}
