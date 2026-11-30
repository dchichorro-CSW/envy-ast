/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_generic_macro.c
* Description: Compliant C case: generic macro.
********************************************************************************
*/

/* Chapter 23 compliant: generic selections used the way the chapter intends — in
   the body of a function-like macro, with the macro's own argument supplying the
   controlling expression, so the macro adapts to whatever a caller passes.

   Each list names at least one real type, the default association is written last,
   every association names a type the controlling expression could actually have,
   and the controlling expressions carry no side effect. */
#define TYPE_RANK(x) _Generic((x),      \
                              int: 1,   \
                              long: 2,  \
                              double: 3,\
                              default: 0)

/* A default written first is equally acceptable. */
#define IS_KNOWN(x) _Generic((x), default: 0, int: 1, long: 1)

/* A list with no default at all is fine — the rules only constrain where a
   default goes, not whether there is one. */
#define WIDTH(x) _Generic((x), int: 4, long: 8)

static int describe(int value, long span, double scale); //@ R207 R207 R207
static int describe(int value, long span, double scale) //@ R207 R207 R207
{
    int total = 0;                          //@ R207

    total += TYPE_RANK(value);
    total += TYPE_RANK(span);
    total += TYPE_RANK(scale);
    total += IS_KNOWN(value);
    total += WIDTH(span);

    return total;
}
