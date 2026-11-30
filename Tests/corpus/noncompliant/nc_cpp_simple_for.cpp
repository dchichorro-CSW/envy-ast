/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_simple_for.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 9.5.1 (R384).
********************************************************************************
*/

/*
 * R384 non-compliant — MISRA C++:2023 Rule 9.5.1. A legacy for statement should
 * be simple.
 *
 * The rationale is about what review costs rather than about defects. How many
 * times a legacy for loop runs is decided by expressions the author wrote, so
 * establishing that it runs the intended number of times means reading all of
 * them and everything that can affect them. A range-for or a library algorithm
 * needs no such argument, because the count is not user-provided.
 *
 * Six clauses, and each case below breaks a different one.
 */
#include <cstdint>

namespace corpus
{
bool fill(std::int32_t& slot);
void use(std::int32_t value);

std::uint64_t wide_bound = 0U;                  //@ R340

void loops()
{
    // Clause 1 — the counter is declared outside, so the loop does not say where
    // it starts.
    std::int32_t declared_outside = 0;
    for (; declared_outside < 10; ++declared_outside)   //@ R384
    {
    }

    // Clause 2 — an equality test is not a relational one, and says nothing about
    // which side of the bound the counter is on.
    for (std::int32_t i = 0; i != 10; ++i)              //@ R384
    {
    }

    // Clause 3 — a plain increment or decrement, and nothing else.
    for (std::int32_t i = 0; i < 10; i = i + 1)         //@ R384
    {
    }

    // Clause 4 — the bound is a wider type than the counter and is not a constant,
    // so nothing here says the comparison behaves as it reads.
    for (std::uint32_t i = 0U; i < wide_bound; ++i)     //@ R384
    {
    }

    // Clause 6 — the counter is handed to something that can write to it, and the
    // call site does not say so.
    for (std::int32_t i = 0; i < 10; ++i)               //@ R384
    {
        static_cast<void>(fill(i));
    }

    // Clause 5 — the bound is a variable the loop changes.
    std::int32_t bound = 10;
    for (std::int32_t i = 0; i < bound; ++i)            //@ R384
    {
        bound = bound - 1;
    }

    use(declared_outside);
}
} // namespace corpus
