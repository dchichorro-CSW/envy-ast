/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_generic_association_shape.c
* Description: Compliant C case: generic association shape.
********************************************************************************
*/

/* Compliant, and the missing half of three chapter 23 rules: each had a
   non-compliant fixture and no compliant one, so nothing had ever checked them
   for false positives. Chapter 23 fires 0 on all eight C reference builds — no
   production C in the set uses _Generic at all — which makes these fixtures the
   only thing standing behind the three detectors.

   R196 (23.3) — an association list that names at least one actual type. A list
   consisting only of 'default' decides nothing, since the default result is
   produced unconditionally; one real association is enough to make the construct
   mean something, with or without a default beside it.

   R197 (23.4) — associations may only name types the controlling expression could
   actually have. It loses its top-level qualifiers and decays before the
   comparison, so a qualified, array or function type could never be selected. A
   *pointer to* a qualified type is a different matter and is permitted: the
   qualification is on the pointee, not on the association's own type.

   R201 (23.8) — a default association written first or last. Both placements are
   compliant and both are here; only a default buried among the type-specific
   entries is not. */
#include <stdint.h>

#define WIDTH_OF(x)   _Generic((x), int32_t: 4, int64_t: 8, default: 0)

#define DEFAULT_FIRST(x) _Generic((x), default: 0, int32_t: 1, double: 2)

#define DEFAULT_LAST(x)  _Generic((x), int32_t: 1, double: 2, default: 0)

/* No default at all, which R196 permits: the list names real types, so the
   selection decides something. A controlling expression matching nothing here is
   a constraint violation the compiler reports, not a finding. */
#define EXACTLY_TWO(x) _Generic((x), int32_t: 1, int64_t: 2)

/* A pointer to a const-qualified type. The association's own type is
   'const int32_t *', which is unqualified at the top level and is exactly what a
   pointer to a read-only object converts to. */
#define POINTS_AT_CONST(p) _Generic((p), const int32_t *: 1, int32_t *: 2, default: 0)

static int32_t widths(int32_t narrow, int64_t wide);
static int32_t widths(int32_t narrow, int64_t wide)
{
    return WIDTH_OF(narrow) + WIDTH_OF(wide) + EXACTLY_TWO(narrow);
}

static int32_t placements(int32_t counted, double measured);
static int32_t placements(int32_t counted, double measured)
{
    return (DEFAULT_FIRST(counted) + DEFAULT_LAST(measured)) +
           (DEFAULT_FIRST(measured) + DEFAULT_LAST(counted));
}

static int32_t qualification(int32_t* writable, const int32_t* readable);
static int32_t qualification(int32_t* writable, const int32_t* readable)
{
    /* Written through, so leaving 'writable' unqualified is what Rule 8.13 asks
       for — and it is the whole reason POINTS_AT_CONST can tell the two apart. */
    *writable = 0;

    return POINTS_AT_CONST(writable) + POINTS_AT_CONST(readable);
}

static int32_t exercise_generic_shape(void);
static int32_t exercise_generic_shape(void)
{
    int32_t       value    = 1;
    const int32_t constant = 2;

    return (widths(value, 3) + placements(value, 4.0)) +
           qualification(&value, &constant);
}
