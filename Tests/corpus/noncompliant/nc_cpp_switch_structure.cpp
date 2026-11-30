/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_switch_structure.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 9.4.2 (R383).
********************************************************************************
*/

/*
 * R383 non-compliant — MISRA C++:2023 Rule 9.4.2. One rule where MISRA C states
 * six, so every clause of its amplification reports the same ID.
 *
 * The switch syntax allows a great deal that is not a structured selection: a
 * label anywhere inside the body, a branch that falls into the next, a single
 * branch, no default. The rule pins all of it down at once.
 *
 * Two clauses have no MISRA C counterpart, because C has neither construct: an
 * init-statement that is an expression rather than a declaration, and an
 * ordinary label written into a switch label group.
 */
#include <cstdint>

namespace corpus
{
std::int32_t next(std::int32_t value);

void falls_into_the_next_branch(std::int32_t value)
{
    switch (value)
    {
        case 1:                             //@ R383
            value = 2;
        case 2:
            value = 3; //@ R302 R302
            break;
        default:
            break;
    }
}

void no_default_label(std::int32_t value)
{
    switch (value)                          //@ R383
    {
        case 1:
            break;
        case 2:
            break;
    }
}

void a_single_branch(std::int32_t value)
{
    switch (value)                          //@ R383
    {
        default:
            break;
    }
}

void default_between_the_cases(std::int32_t value)
{
    switch (value)
    {
        case 1:
            break;
        default:                            //@ R383
            break;
        case 2:
            break;
    }
}

void statement_before_the_first_label(std::int32_t value)
{
    switch (value)                          //@ R383
    {
        // Rule 0.0.1 as well, and the two agree: 9.4.2's own rationale for this
        // clause is that a statement before the first label is either an
        // uninitialized variable or unreachable code.
        value = 0;                          //@ R300
        case 1:
            break;
        default:
            break;
    }
}

void label_nested_in_an_inner_block(std::int32_t value)
{
    switch (value)
    {
        case 1:                             //@ R383
        {
            // Clause 2: a label must sit directly in the switch body. This one is
            // inside a nested block, which also leaves the branch above it able to
            // reach its end — two clauses of the same rule, from one construct.
            case 2:                         //@ R383
                break;
        }
        default:
            break;
    }
}

void expression_init_statement(std::int32_t value)
{
    switch (next(value); value)             //@ R383
    {
        case 1:
            break;
        default:
            break;
    }
}

void ordinary_label_in_a_group(std::int32_t value)
{
    switch (value)
    {
        case 1:
        AGAIN:                              //@ R383
            value = 2; //@ R302
            break;
        default:
            goto AGAIN;                     //@ R386 R388
    }
}

// Clause 7's exception, and the three ways of falling outside it. The exception is
// narrow on purpose: only an *unscoped* enumeration with *no fixed underlying type*
// has a bounded set of values, so only there can a default label be unreachable.
//
// These live here rather than in the compliant file because Rule 10.2.2 advises
// that an enumeration should be scoped — so the very shape the exception requires
// is one another rule argues against.
enum Colours { RED, GREEN, BLUE };          //@ R395
enum class Scoped { FIRST, SECOND };
enum Fixed : std::int32_t { LOW, HIGH };    //@ R395

void every_enumerator_listed(Colours colour)
{
    // R383 must stay silent here: all three enumerators appear, the type is
    // unscoped and its underlying type is not fixed.
    switch (colour)
    {
        case RED:
        case GREEN:
            break;
        case BLUE:
            break;
    }
}

void one_enumerator_missing(Colours colour)
{
    switch (colour)                         //@ R383
    {
        case RED:
            break;
        case GREEN:
            break;
    }
}

void a_scoped_enumeration(Scoped value)
{
    // A scoped enumeration has a fixed underlying type by definition, so any value
    // of that type is valid and the default label is needed.
    switch (value)                          //@ R383
    {
        case Scoped::FIRST:
            break;
        case Scoped::SECOND:
            break;
    }
}

void a_fixed_underlying_type(Fixed value)
{
    switch (value)                          //@ R383
    {
        case LOW:
            break;
        case HIGH:
            break;
    }
}
} // namespace corpus
