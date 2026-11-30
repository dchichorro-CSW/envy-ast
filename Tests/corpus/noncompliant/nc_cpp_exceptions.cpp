/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_exceptions.cpp
* Description: Non-compliant C++ case: exceptions.
********************************************************************************
*/

/*
 * R370 / R371 / R427 / R428 / R430 / R463 / R471 / R473 non-compliant — MISRA
 * C++:2023 Rules 8.3.1, 8.3.2, 18.1.1, 18.1.2, 18.3.2, 22.3.1, 26.3.1 and 28.6.1.
 * Unary minus on an unsigned operand and the unary plus that does nothing; an
 * exception thrown as a pointer, whose ownership nothing settles; a rethrow with
 * no handler to rethrow from; an exception of class type caught by value, which
 * slices it; assert given a condition already known at compile time; the vector
 * specialization that is a different container wearing the same name; and
 * std::move on operands it cannot move.
 */
#include <cassert>
#include <cstdint>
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

void throws_pointer()
{
    static Failure held{ 1 };               //@ R339
    throw &held;                            //@ R427
}

void rethrows_outside_handler()
{
    throw;                                  //@ R428
}

void catches_by_value()
{
    try
    {
        throws_pointer();
    }
    catch (Failure failure)                 //@ R430
    {
        static_cast<void>(failure.code());
    }
}

void rethrow_from_lambda()
{
    try
    {
        throws_pointer();
    }
    catch (const Failure&)
    {
        auto later = []() { throw; };       //@ R428
        static_cast<void>(later);
    }
}

std::uint32_t negated(std::uint32_t value)
{
    return -value;                          //@ R370
}

std::int32_t promoted(std::int32_t value)
{
    return +value;                          //@ R371
}

void always_true()
{
    assert(1 == 1);                         //@ R463
}

std::vector<bool> flags()                   //@ R471
{
    return std::vector<bool>{};             //@ R471
}

std::int32_t moves_a_constant(const std::int32_t source)
{
    std::int32_t target = std::move(source);        //@ R473
    return target;
}

std::int32_t moves_an_rvalue()
{
    std::int32_t target = std::move(42);    //@ R473
    return target;
}

} // namespace corpus