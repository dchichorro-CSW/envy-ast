/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lambda_capture.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 8.1.1 and 8.1.2 (R357, R358).
********************************************************************************
*/

/*
 * R357 / R358 non-compliant — MISRA C++:2023 Rules 8.1.1 and 8.1.2. Two
 * questions about the same construct: what a default capture on a non-transient
 * lambda leaves unsaid, and the sharper case where what it silently captures is
 * 'this'.
 *
 * A default capture names nothing, so the only way to learn what the closure
 * depends on is to read its whole body — and that list is exactly what a reader
 * needs in order to check that no reference and no captured pointer will be
 * dangling by the time the lambda is called.
 *
 * Both defaults are in scope, '[&]' and '[=]'. Rule 8.1.2 says so in as many
 * words: it applies to capture by value and capture by reference alike, because
 * a pointer captured by copy copies the pointer, not what it addresses.
 *
 * Rule 8.1.1 is Required where 8.1.2 is Advisory, and the two report together on
 * the member cases: a '[=]' reaching a member is both an unnamed capture and a
 * hidden 'this'.
 */
#include <cstdint>

namespace corpus
{
std::int32_t bound_to_a_variable(std::int32_t value)
{
    auto by_reference = [&]() { return value + 1; };    //@ R358

    return by_reference();
}

std::int32_t copied_by_default(std::int32_t value)
{
    auto by_copy = [=]() { return value + 1; };         //@ R358

    return by_copy();
}

auto returned_to_the_caller(std::int32_t value)
{
    return [=]() { return value; };                     //@ R358
}

struct Holder
{
    std::int32_t seed;

    // What is captured here is not 'seed' but the object pointer, so the closure
    // reads through 'this' whenever it is finally called.
    auto by_reference_default()
    {
        return [&]() { return seed; };                  //@ R357 R358
    }

    auto by_copy_default()
    {
        return [=]() { return seed; };                  //@ R357 R358
    }
};

std::int32_t assigned_later(std::int32_t value)
{
    // Declared with an explicit capture and then reassigned to a lambda with a
    // default one — the second closure outlives its full expression exactly as
    // the first does.
    auto chosen = [value]() { return value; };

    static_cast<void>(chosen);

    auto other = [&]() { return value * 2; };           //@ R358

    return other();
}
} // namespace corpus
