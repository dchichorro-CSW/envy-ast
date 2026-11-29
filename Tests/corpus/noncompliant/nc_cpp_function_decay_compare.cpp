/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_function_decay_compare.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.11.3 (R355).
********************************************************************************
*/

/*
 * R355 non-compliant — MISRA C++:2023 Rule 7.11.3 where a function becomes a pointer
 * as an operand: compared with a null pointer, as the standard's own example
 * `f == nullptr` is, compared with a pointer to function held elsewhere — the two
 * findings that stay on the C++ reference builds — and given unary plus, as its
 * `+f` is. None of these is a static_cast or an object of pointer-to-function type
 * receiving the value; the compliant spelling takes the address with '&'. Unary plus
 * is Rule 8.3.2's as well.
 */
#include <cstdint>

namespace corpus
{
using Handler = void (*)();

void plain();
void other();

bool is_current(const Handler current)
{
    return current == plain;                //@ R355
}

bool is_neither(const Handler current)
{
    return (other != current) && (current != plain);   //@ R355 R355
}

Handler promoted()
{
    return +plain;                          //@ R371 R355
}
} // namespace corpus
