/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_generic_argument_once.c
* Description: Non-compliant case for MISRA C:2025 Rule 23.7 (R200).
********************************************************************************
*/

/* R200 non-compliant: a macro that hands one of its own arguments to a generic
   selection, but does not expand that argument exactly once in every branch.

   The controlling expression of a generic selection is never evaluated — only its
   type is read — so whatever the argument does has to happen somewhere else in the
   replacement list, and the same number of times whichever association the type
   picks. Otherwise what a caller's argument does changes with its type. */
static int rank_narrow(int value);          //@ R207 R207
static int rank_wide(int value);            //@ R207 R207

/* The count depends on which association is selected: the default branch drops the
   argument altogether. */
#define RANK(x) _Generic((x), int: rank_narrow(x), long: rank_wide(x), default: 0) //@ R200

/* Every association expands the argument, but not the same number of times. */
#define UNEVEN(x) _Generic((x), int: (rank_narrow(x) + rank_wide(x)), default: rank_wide(x)) //@ R200

/* Consistent across the associations, and still wrong: the argument reaches the
   program twice whichever branch is taken. */
#define TWICE(x) _Generic((x), int: (rank_narrow(x) + rank_wide(x)), default: (rank_wide(x) + rank_narrow(x))) //@ R200

/* The same count, reached the other way — once outside the selection and once
   inside every association. */
#define OUTSIDE_TOO(x) (rank_narrow(x) + _Generic((x), int: rank_wide(x), default: rank_wide(x))) //@ R200

static int classify(int value);             //@ R207 R207
static int classify(int value)              //@ R207 R207
{
    int total = 0;                          //@ R207

    total += RANK(value);
    total += UNEVEN(value);
    total += TWICE(value);
    total += OUTSIDE_TOO(value);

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
