/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_parameters.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant — MISRA C++:2023 Rule 10.1.1.
 *
 * The qualifier where the function only reads, and the three exceptions the
 * standard states where it would be wrong to ask for it:
 *
 *   1. the target is not an object type, so there is no const form to ask for;
 *   2. the parameter is passed on to something whose target is not const, so the
 *      qualifier could not be added without changing that too; and
 *   3. the target is modified in the function, which is the whole reason a
 *      non-const parameter would be right.
 *
 * An unnamed parameter is outside the rule as well — it cannot be used at all, so
 * nothing turns on how it is qualified.
 */
#include <cstdint>

namespace corpus
{
struct Reading
{
    std::int32_t first;
    std::int32_t second;
};

void store(Reading& target);

std::int32_t sum(const Reading& taken)
{
    return taken.first + taken.second;
}

std::int32_t sum_through_a_pointer(const Reading* taken)
{
    return taken->first + taken->second;
}

void clear(Reading& target)
{
    target.first  = 0;
    target.second = 0;
}

void hand_on(Reading& taken)
{
    // Exception 2: 'store' takes a mutable reference, so this one cannot become
    // const without changing that too.
    store(taken);
}

void invoke(void (*operation)(Reading&), Reading& target)
{
    // Exception 1: a function type has no const-qualified form.
    operation(target);
}

void ignores_its_argument(Reading&)
{
}
} // namespace corpus
