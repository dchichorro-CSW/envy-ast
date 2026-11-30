/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_exceptions.cpp
* Description: Compliant C++ case: exceptions.
********************************************************************************
*/

/*
 * Compliant for the exception, expression and library rules above, and a guard
 * for each exception those rules carry:
 *
 *  - An exception is thrown by value and caught by reference to const, so nothing
 *    is sliced and no ownership question arises.
 *  - An empty throw inside a catch handler is exactly what Rule 18.1.2 permits;
 *    catch (...) names nothing, so Rule 18.3.2 has nothing to slice.
 *  - assert on a run-time condition is the ordinary case, and assert(false) marks
 *    an unreachable path — Rule 22.3.1's own exception.
 *  - Unary minus on a signed operand is not Rule 8.3.1's business.
 *  - std::vector of a type other than bool is an ordinary container.
 *  - std::move on a non-const lvalue is what the function is for.
 */
#include <cassert>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace corpus
{
class Failure
{
public:
    explicit Failure(std::int32_t code) : reason(code)
    {
    }

    std::int32_t code() const
    {
        return reason;
    }

private:
    std::int32_t reason;
};

void throws_by_value()
{
    throw Failure{ 1 };
}

std::int32_t catches_by_reference()
{
    try
    {
        throws_by_value();
    }
    catch (const Failure& failure)
    {
        return failure.code();
    }

    return 0;
}

void rethrows_from_handler()
{
    try
    {
        throws_by_value();
    }
    catch (const Failure&)
    {
        throw;
    }
}

void catches_everything()
{
    try
    {
        throws_by_value();
    }
    catch (...)
    {
    }
}

void checked(std::int32_t value)
{
    assert(value > 0);
}

void unreachable()
{
    assert(false);
}

void unreachable_with_reason()
{
    assert(false && "this path is not expected");
}

std::int32_t negated(std::int32_t value)
{
    return -value;
}

std::vector<std::int32_t> counters()
{
    return std::vector<std::int32_t>{};
}

std::string moved(std::string source)
{
    std::string target = std::move(source);
    return target;
}

} // namespace corpus