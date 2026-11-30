/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lambda_pointer_explicit.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.11.3 (R355).
********************************************************************************
*/

/*
 * R355 compliant — MISRA C++:2023 Rule 7.11.3 where a lambda's conversion to a pointer to
 * function is written out or happens where the language says a pointer is wanted: a
 * static_cast to the pointer type, of a lambda held in a variable and of one written in
 * place; a default argument, which initializes the parameter it belongs to; and a function
 * template instantiated with a closure, whose body initializes a pointer from it.
 */
#include <cstdint>

namespace corpus
{
using Handler = void (*)();

void schedule(Handler handler = []() {});

template <typename Callable>
Handler as_pointer(const Callable& callable)
{
    const Handler pointer = callable;

    return pointer;
}

void written_out()
{
    const auto quiet = []() {};

    const auto cast    = static_cast<Handler>(quiet);
    const auto inplace = static_cast<Handler>([]() {});

    schedule();
    schedule(cast);
    schedule(inplace);
    schedule(as_pointer(quiet));
}
} // namespace corpus
