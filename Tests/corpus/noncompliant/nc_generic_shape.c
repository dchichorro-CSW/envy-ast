/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_generic_shape.c
* Description: Non-compliant C case: generic shape.
********************************************************************************
*/

/* Chapter 23 shape defects, each in a macro so R194 stays quiet.

   R196: a selection whose only association is the default decides nothing.
   R201: a default association buried among the type-specific ones is easy to miss.
   R197: an association naming a type the controlling expression can never have —
         it loses its qualifiers and decays before the match is made, and an
         unnamed structure is a type nothing else can name. */
#define ONLY_DEFAULT(x) _Generic((x), default: 0)
#define MIDDLE_DEFAULT(x) _Generic((x), long: 1, default: 0, int: 2)
#define QUALIFIED(x) _Generic((x), const int: 1, default: 0)
#define VOLATILE_ASSOC(x) _Generic((x), volatile int: 1, default: 0)
#define ARRAY_ASSOC(x) _Generic((x), int[4]: 1, default: 0)
#define ANON_ASSOC(x) _Generic((x), struct { int a; }: 1, default: 0)

static int classify(int value);             //@ R207 R207
static int classify(int value)              //@ R207 R207
{
    int total = 0;                          //@ R207

    total += ONLY_DEFAULT(value);      //@ R196
    total += MIDDLE_DEFAULT(value);    //@ R201
    total += QUALIFIED(value);         //@ R197
    total += VOLATILE_ASSOC(value);    //@ R197
    total += ARRAY_ASSOC(value);       //@ R197
    total += ANON_ASSOC(value);        //@ R197

    return total;
}
