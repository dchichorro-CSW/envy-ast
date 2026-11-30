/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_declarator_forms.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 6.0.1 and 7.11.2 (R326, R354).
********************************************************************************
*/

/*
 * R326 / R354 non-compliant — MISRA C++:2023 Rules 6.0.1 and 7.11.2. Two rules
 * about what a declaration or a call looks like rather than what it computes.
 *
 * 6.0.1: a block scope declaration must not be visually ambiguous. Both shapes
 * come from one place — a function declaration and an object definition
 * initialized with parentheses are hard to tell apart by eye, and the grammar
 * resolves the ambiguity the way the reader usually did not mean.
 *
 * 7.11.2: an array passed as an argument decays to a pointer, and the decay
 * drops the bound — which was the only thing that made a bounds error inside the
 * callee detectable.
 */
#include <cstddef>
#include <cstdint>

namespace corpus
{
class Widget
{
};

void by_pointer(std::int32_t* values);
void by_sized_parameter(std::int32_t values[10]);
void log(char const* text);

void ambiguous_declarations(std::int32_t given)
{
    void declared_here();                   //@ R326
    Widget built();                         //@ R326
    std::int32_t (copy) = given;            //@ R326 R302

    static_cast<void>(copy);
}

void arrays_losing_their_bound()
{
    std::int32_t values[4] = {};            //@ R399
    char const   message[] = "Hello";

    by_pointer(values);                     //@ R354
    by_sized_parameter(values);             //@ R354

    // The exception is about a sentinel, not a bound: a string *literal* ends in
    // a null character. An array initialized from one does not carry that
    // guarantee to the callee, so it decays like any other array.
    log(message);                           //@ R354
}

// The compliant answers to Rule 7.11.2 that need a C-style array to demonstrate.
// Each keeps the bound, so R354 must stay silent on all three — but declaring the
// array to pass is itself a Rule 11.3.1 finding, which is why they cannot live in
// the compliant file.
void by_fixed_reference(std::int32_t (&values)[4]);

template<std::size_t N>
void by_deduced_bound(std::int32_t (&values)[N]);

void bounds_that_survive_the_call()
{
    std::int32_t values[4] = {};            //@ R399

    by_fixed_reference(values);
    by_deduced_bound(values);
}
} // namespace corpus
