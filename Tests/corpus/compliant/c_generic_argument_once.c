/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_generic_argument_once.c
* Description: Compliant case for MISRA C:2025 Rule 23.7 (R200).
********************************************************************************
*/

/* R200 compliant: a macro that hands one of its own arguments to a generic selection
   and expands it exactly once, the same number of times whichever association the
   type picks.

   The controlling expression is never evaluated — only its type is read — so the
   argument has to reach the program elsewhere in the replacement list, and reach it
   the same number of times in every branch. */
static int rank_narrow(int value);          //@ R207 R207
static int rank_wide(int value);            //@ R207 R207

/* The selection chooses which function to call and the argument is applied once,
   outside it: whatever the type, the argument is evaluated exactly once. */
#define APPLY(x) (_Generic((x), int: &rank_narrow, default: &rank_wide)(x))

/* The other way round: the argument appears once in every association's result, so
   the count is the same whichever is selected. */
#define APPLY_EACH(x) _Generic((x), int: rank_narrow(x), default: rank_wide(x))

/* More associations, same arrangement. */
#define APPLY_THREE(x) \
    _Generic((x), int: rank_narrow(x), long: rank_wide(x), default: rank_wide(x))

/* A type query: the argument reaches only the controlling expression, which is
   never evaluated, and every result is a constant. Nothing is repeated because
   nothing is evaluated at all. */
#define IS_WIDE(x) _Generic((x), int: 0, long: 1, default: 0)

static int classify(int value);             //@ R207 R207
static int classify(int value)              //@ R207 R207
{
    int total = 0;                          //@ R207

    total += APPLY(value);
    total += APPLY_EACH(value);
    total += APPLY_THREE(value);
    total += IS_WIDE(value);

    return total;
}

static int rank_narrow(int value)           //@ R207 R207
{
    return value;
}

static int rank_wide(int value)             //@ R207 R207
{
    return value + 1;
}
