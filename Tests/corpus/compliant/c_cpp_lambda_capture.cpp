/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lambda_capture.cpp
* Description: Compliant case for MISRA C++:2023 Rules 8.1.1 and 8.1.2 (R357, R358).
********************************************************************************
*/

/*
 * R357 / R358 compliant — MISRA C++:2023 Rules 8.1.1 and 8.1.2. Two ways to
 * satisfy each, and all of them are here.
 *
 * A non-transient lambda may name its captures — then the dependencies are
 * written down and a reader can check each one. Or the lambda may be transient,
 * meaning it cannot outlive its captures, in which case the rule does not apply:
 * the standard's own compliant example is a lambda invoked where it is written.
 *
 * The last case is the one that distinguishes the two, and it is deliberately a
 * default capture: 'immediately invoked' is a property of what encloses the
 * lambda, not of its capture list.
 */
#include <cstdint>

namespace corpus
{
std::int32_t named_captures(std::int32_t value, std::int32_t step)
{
    auto by_value = [value, step]() { return value + step; };

    return by_value();
}

std::int32_t named_reference_capture(std::int32_t value)
{
    auto by_reference = [&value]() { return value + 1; };

    return by_reference();
}

std::int32_t captures_nothing(std::int32_t value)
{
    auto independent = [](std::int32_t given) { return given + 1; };

    return independent(value);
}

struct Holder
{
    std::int32_t seed;

    auto captures_this_explicitly()
    {
        // Written out, so nothing about the closure's dependence on the object is
        // hidden — which is the whole of what Rule 8.1.1 asks.
        return [this]() { return seed; };
    }

    auto copies_the_object()
    {
        // The object itself is copied, so the closure depends on nothing that can
        // outlive it.
        return [self = *this]() { return self.seed; };
    }
};

std::int32_t immediately_invoked(std::int32_t value, std::int32_t low)
{
    // Called on the spot, so the closure is gone by the end of the statement and
    // no capture of it can be found dangling later. The rule does not apply.
    const std::int32_t clamped = [&]()
    {
        if (value < low)
        {
            return low;
        }

        return value;
    }();

    return clamped;
}
} // namespace corpus
