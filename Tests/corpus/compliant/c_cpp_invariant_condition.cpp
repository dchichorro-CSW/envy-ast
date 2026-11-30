/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_invariant_condition.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.0.2 (R301).
********************************************************************************
*/

/*
 * R301 compliant — MISRA C++:2023 Rule 0.0.2. Every controlling expression here
 * can take either value, and the four that cannot are the exemptions.
 *
 *   - a loop whose condition is always true is a deliberate infinite loop, not a
 *     mistake;
 *   - 'do { } while ( false )' is the macro idiom, which exists precisely to make
 *     a multi-statement macro behave as one statement;
 *   - the condition of a constexpr if *must* be a constant expression, so it
 *     cannot be criticised for being one — the amplification excludes it by name;
 *     and
 *   - a condition that is constant only because a type was substituted into it
 *     was not written as an invariant one. 'sizeof( T) > 100' is a real question
 *     of the template and a fixed answer of each instantiation.
 */
#include <cstdint>

namespace corpus
{
bool decide();
void consume(std::int32_t value);

void ordinary_conditions(std::int32_t given)
{
    if (given > 0)
    {
    }

    while (decide())
    {
    }

    if (decide() && (given > 0))
    {
    }

    const std::int32_t chosen = decide() ? 1 : 2;

    consume(chosen);
}

void deliberate_infinite_loop(std::int32_t& counter)
{
    while (true)
    {
        ++counter;

        if (counter > 10)
        {
            break;
        }
    }
}

void the_macro_idiom(std::int32_t& counter)
{
    do
    {
        ++counter;
    } while (false);
}

template<typename T>
std::int32_t width_of()
{
    if constexpr (sizeof(T) > 100U)
    {
        return 1;
    }
    else
    {
        return 2;
    }
}

std::int32_t narrow()
{
    return width_of<char>();
}
} // namespace corpus
