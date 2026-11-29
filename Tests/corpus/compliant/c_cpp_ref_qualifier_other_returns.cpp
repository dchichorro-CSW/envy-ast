/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_ref_qualifier_other_returns.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.4 (R344).
********************************************************************************
*/

/*
 * R344 compliant — MISRA C++:2023 Rule 6.8.4 and return statements that are not the
 * member's own.
 *
 * The rule looks at the return expressions of the member function's definition. A
 * lambda written in it returns from the lambda, and a member of a class local to it
 * returns from that member, whose 'this' is another object; neither is a return
 * expression of the enclosing function, which here hands back a value or a pointer
 * that is none of its own. A static data member is not a subobject either, however it
 * is named. And a pointer copied out of 'this' into a local designates the object only
 * indirectly, which the rule leaves to Rule 6.8.1 — the standard's own example of
 * where the rule does not apply. Nor does it apply to a defaulted assignment operator,
 * which has no definition anybody wrote: the compiler writes one for an operator that
 * is used, returning '*this', defaulted in the class or out of it — the second
 * user-provided, which Rules 15.0.1 and 15.0.2 report for reasons of their own. Until
 * 2026-10-18 all but the indirect pointer were reported.
 */
#include <cstdint>

namespace corpus
{
class Counter
{
public:
    static const std::int32_t limit;

    const std::int32_t& limit_through_this() const
    {
        return this->limit;
    }

    std::int32_t* first_through_lambda()
    {
        const auto first = [this]() -> std::int32_t* { return &cells[0]; };

        return (first() != nullptr) ? spare : nullptr;
    }

    std::int32_t* through_local_class()
    {
        struct Local
        {
            std::int32_t  count;
            std::int32_t& count_of() &
            {
                return count;
            }

            Local* self() &
            {
                return this;
            }
        };

        Local local{3};

        local.count_of() = 4;

        return (local.self() != nullptr) ? spare : nullptr;
    }

    Counter* indirect()
    {
        Counter* const me = this;

        return me;
    }

private:
    std::int32_t  cells[2] = {0, 0};
    std::int32_t* spare    = nullptr;
};

const std::int32_t Counter::limit = 8;

struct Span
{
    std::int32_t first;
    std::int32_t last;

    Span& operator=(const Span& other) = default;
    Span& operator=(Span&& other)      = default;
};

struct Range
{
    std::int32_t low;
    std::int32_t high;

    Range& operator=(const Range& other); //@ R415 R416
};

Range& Range::operator=(const Range& other) = default; //@ R416

std::int32_t assign(Span& target, const Span& source, Range& range, const Range& given)
{
    target = source;
    target = Span{given.low, given.high};
    range  = given;

    return target.first + range.high;
}
} // namespace corpus
