/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_reserved_library_names.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.10 (R072).
********************************************************************************
*/

/* R072 (5.10) non-compliant: identifiers the library clause declares at file scope,
   declared by the program at file scope -- functions, a type, a tag and enumeration
   constants -- whether or not the header that declares them is included. Until
   2026-10-17 the rule knew only the names some chapter-21 rule bans, which left out
   'abs', 'sin' and 'memset', and it never asked an enumeration constant at file scope
   at all, the enumeration being its declaration context: '_low' went unreported too.
   Nor, until the review of 2026-10-17, one whose enumeration is declared in a member's
   type at file scope: C gives a structure or union no scope of its own, so '_nested',
   'fputc', 'getchar' and '_deep' have file scope as much as '_low' does. The union is
   Rule 19.2's (R133). */
#include <stddef.h>
#include <stdint.h>

static int32_t abs(int32_t x)                    //@ R072
{
    return (x < 0) ? -x : x;
}

extern double sin(double x);                     //@ R072 R088

void *memset(void *s, int32_t c, size_t n);      //@ R072 R088

typedef uint32_t clock_t;                        //@ R072

struct tm                                        //@ R072
{
    int32_t seconds;
};

enum { _low, fclose };                           //@ R072 R072

struct holder
{
    enum { _nested, fputc } kind;                //@ R072 R072
};

union choice                                     //@ R133
{
    enum { getchar } pick;                       //@ R072
    int32_t raw;
};

struct outer
{
    struct
    {
        enum { _deep } level;                    //@ R072
    } inner;
};

static int32_t uses(void);
static int32_t uses(void)
{
    const struct tm     when  = { 0 };
    const clock_t       ticks = 0U;
    const struct holder held  = { _nested };
    const union choice  made  = { getchar };
    const struct outer  deep  = { { _deep } };

    return abs(when.seconds) + (int32_t)ticks + (int32_t)fclose + (int32_t)_low +
           (int32_t)held.kind + (int32_t)fputc + (int32_t)made.pick + (int32_t)deep.inner.level;
}
