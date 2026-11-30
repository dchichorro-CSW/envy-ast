/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lambda_pointer_objects.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.11.3 (R355).
********************************************************************************
*/

/*
 * R355 compliant — MISRA C++:2023 Rule 7.11.3 over a lambda converted to a pointer to
 * function where the pointer lands in an object of pointer-to-function type. A lambda that
 * captures nothing converts to such a pointer through its closure's conversion function,
 * and the standard's own example marks `void ( *p )() = lam;` compliant, as it does the same
 * initialization from a function: variables initialized and assigned, a reference to a
 * pointer, which binds a temporary one, and a generic lambda converted to the signature the
 * variable names. A lambda that is only called, or handed on as the closure it is, converts
 * to nothing.
 */
#include <cstdint>

namespace corpus
{
using Handler = void (*)();
using Visitor = void (*)(std::int32_t value);

template <typename Callable>
void invoke(const Callable& callable)
{
    callable();
}

void held_in_objects()
{
    const auto quiet = []() {};
    const auto other = []() {};
    const auto any   = [](auto value) { static_cast<void>(value); };

    Handler        held    = quiet;
    const Handler& bound   = other;
    Visitor        visitor = any;

    held = other; //@ R302

    held();
    bound();
    visitor(1);
    quiet();
    invoke(other);
}
} // namespace corpus
