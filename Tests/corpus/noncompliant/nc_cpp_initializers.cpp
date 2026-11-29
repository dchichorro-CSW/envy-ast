/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_initializers.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 11.6.1 and 6.8.4 (R401, R344).
********************************************************************************
*/

/*
 * R401 / R344 non-compliant — MISRA C++:2023 Rules 11.6.1 and 6.8.4.
 *
 * 11.6.1: a variable defined without a value has two states where one would do,
 * and only the later one is what the code is about. The rule's stated intent is
 * not that a variable be given *some* value, but that it be given the value it
 * will actually be read with — so where that value is not known yet, the answer
 * is to move the definition down to where it is.
 *
 * Note this is not Rule 11.6.2. That rule asks whether an object is *read* before
 * being set, which is a question about paths; this one asks only whether the
 * definition carries an initializer. The first case below satisfies 11.6.2 — it
 * is assigned on both paths before any read — and still breaches this rule.
 *
 * 6.8.4: a member handing back a reference to its own object should be
 * ref-qualified, or a temporary can call it and the reference outlives the object
 * by the end of the full expression.
 */
#include <cstdint>

namespace corpus
{
std::int32_t choose(bool taken);

std::int32_t assigned_on_every_path(bool taken)
{
    std::int32_t value;                     //@ R401

    if (taken)
    {
        value = 42;
    }
    else
    {
        value = -1;
    }

    return value;
}

std::int32_t an_array_is_not_a_class(bool taken)
{
    std::int32_t values[4];                 //@ R401 R399

    values[0] = choose(taken);

    return values[0];
}

class Unqualified
{
public:
    // Callable on a temporary, and the reference it returns would then outlive the
    // object it refers into.
    std::int32_t& value()                   //@ R344
    {
        return held;
    }

private:
    std::int32_t held = 0;
};

class ConstQualifiedAlone
{
public:
    // 'const &' is not enough on its own: a temporary binds happily to a const
    // lvalue reference. It is an '&&' overload that takes the call away from it.
    std::int32_t const& value() const&      //@ R344
    {
        return held;
    }

private:
    std::int32_t held = 0;
};

// Rule 11.6.1's third exemption: static and thread storage duration are
// zero-initialized by the language, so no initializer is required. R401 must stay
// silent here — but a mutable local with static storage duration is a Rule 6.7.1
// finding, which is why the case cannot live in the compliant file.
std::int32_t counted()
{
    static std::int32_t counter;            //@ R339

    ++counter;

    return counter;
}
} // namespace corpus
