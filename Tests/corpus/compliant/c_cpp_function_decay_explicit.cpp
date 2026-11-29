/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_function_decay_explicit.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.11.3 (R355).
********************************************************************************
*/

/*
 * R355 compliant — MISRA C++:2023 Rule 7.11.3 where the conversion is written out or
 * lands in an object of pointer-to-function type, the forms of the standard's own
 * example and their neighbours:
 *
 *   - the address taken with '&', which converts nothing;
 *   - a function called, its name in parentheses or not;
 *   - an overload chosen by a static_cast to the pointer type it is wanted as;
 *   - a variable initialized, or assigned, from a function — one dropping noexcept on
 *     the way, and a reference to a pointer that binds a temporary one.
 */
#include <cstdint>

namespace corpus
{
using Handler = void (*)();

void plain();
void quiet() noexcept;
void selected(double value);
void selected(std::uint32_t value);

bool written_out()
{
    const bool set = &plain != nullptr;

    (plain)();
    plain();

    const auto chosen = static_cast<void (*)(std::uint32_t)>(selected);
    chosen(1U);

    return set;
}

void held_in_objects()
{
    Handler        held    = plain;
    Handler        dropped = quiet;
    const Handler& bound   = plain;

    held = quiet; //@ R302
    held();
    dropped();
    bound();
}
} // namespace corpus
