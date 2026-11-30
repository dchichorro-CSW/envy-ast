/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unwritten_aggregate.c
* Description: Compliant case for MISRA C:2025 Rule 9.1 (R089).
********************************************************************************
*/

/*
 * R089 - MISRA C:2025 Rule 9.1: every shape that must stay silent.
 *
 * The detector for the element-and-member clause is built as an INVERSION and
 * this file is what that buys. Escapes are not enumerated -- a blacklist is
 * defeated without a sound by a node kind nobody thought of -- so instead the
 * four link kinds a legitimate read is built from are enumerated and everything
 * else disqualifies the variable. Unknown therefore defaults to silence, which
 * is the only direction a MANDATORY guideline may fail in: MISRA permits no
 * deviation against one, so a finding here fails a customer's build with no
 * remedy but changing correct code.
 *
 * Every function below is correct C and must produce nothing.
 */
#include <stdint.h>
#include <string.h>

typedef struct
{
    int32_t first;
    int32_t second;
} pair_t;

/* Defined here rather than declared: Rule 8.19 asks that a non-defining
   declaration of an external object live in a header, and a fixture has none. */
static void fill(pair_t* target)
{
    target->first  = 0;
    target->second = 0;
}

static void consume(const int32_t* values)
{
    (void)values;
}

/* Written before it is read -- the ordinary reason to declare an aggregate
   without an initialiser in the first place. */
static int32_t written_then_read(void)
{
    pair_t held;

    held.first  = 1;
    held.second = 2;

    return held.first;
}

/* Each member written, on different paths and in different statements. The
   detector asks only whether anything writes a member at all, so this is silent
   for the right reason. (A member nothing writes anywhere, beside one that is
   written, is reported now -- nc_unwritten_member.c.) */
static int32_t written_member_by_member(int32_t condition)
{
    pair_t held;

    held.first = 1;
    if (condition > 0)
    {
        held.second = 2;
    }
    else
    {
        held.second = 3;
    }

    return held.second;
}

/* The address leaves, so something else may have written it. Each of these is a
   different node on the way up and each disqualifies by the default rather than
   by a rule of its own. */
static int32_t address_taken(void)
{
    pair_t held;

    fill(&held);

    return held.first;
}

static int32_t cleared_wholesale(void)
{
    pair_t held;

    (void)memset(&held, 0, sizeof(held));

    return held.second;
}

static int32_t array_decays_into_a_call(void)
{
    int32_t held[4];

    consume(held);

    return held[0];
}

static int32_t element_address_taken(void)
{
    int32_t held[4];

    consume(&held[0]);

    return held[1];
}

/* A pointer built from the array is a pointer somebody may write through -- and
   the decay here is the parent of an addition rather than of a subscript, which
   is what tells the two apart. */
static int32_t reached_through_a_pointer(void)
{
    int32_t  held[4];
    int32_t* walk = &held[1];

    *walk = 5;

    return held[1];
}

/* An initialiser, in each of its spellings. */
static int32_t initialised_fully(void)
{
    pair_t held = { 1, 2 };

    return held.first;
}

static int32_t initialised_designated(void)
{
    pair_t held = { .first = 1, .second = 2 };

    return held.second;
}

static int32_t initialised_partially(void)
{
    int32_t held[4] = { 1, 2, 3, 4 };

    return held[3];
}

/* sizeof evaluates nothing, so a mention inside it is neither a read nor an
   escape -- and a detector that called it either would be wrong in one
   direction or inert in the other. */
static uint32_t measured_only(void)
{
    pair_t held;

    return (uint32_t)sizeof(held);
}

/* Static storage is zero-initialised by the language, so the question 9.1 asks
   does not arise. */
static int32_t static_storage(void)
{
    static pair_t held;

    return held.first;
}

/* A volatile object may be written by something outside this program. */
static int32_t volatile_object(void)
{
    volatile pair_t held;

    return held.first;
}

/* Written inside a loop, which is still a write. The detector has no notion of
   order on purpose: it asks only whether anything writes at all. */
static int32_t filled_by_a_loop(void)
{
    int32_t held[4];
    int32_t index = 0;

    for (index = 0; index < 4; ++index)
    {
        held[index] = index;
    }

    return held[0];
}

/* Read BEFORE it is written. A genuine breach, and missed, because the
   whitelist carries no notion of order -- stated here rather than left for
   somebody to find and take for a defect. */
static int32_t read_then_written(void)
{
    pair_t  held;
    int32_t taken = 0;

    taken      = held.first;
    held.first = 1;

    return taken + held.first;
}
