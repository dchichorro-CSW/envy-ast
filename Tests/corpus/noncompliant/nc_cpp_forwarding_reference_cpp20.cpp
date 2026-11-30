/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_forwarding_reference_cpp20.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.6.2 (R474).
********************************************************************************
*/

//@std c++20
/*
 * R474 non-compliant — MISRA C++:2023 Rule 28.6.2 for the forwarding references C++20
 * writes without a template header: an abbreviated function template's 'auto &&', a
 * constrained one, and a function template nothing instantiates -- read all the same,
 * because at C++20 the Microsoft target no longer delays parsing templates. Where the
 * parameter's template parameter has no name to write, the message says to forward it
 * as std::forward<decltype( x )>( x ).
 */
#include <concepts>
#include <cstdint>
#include <string>
#include <utility>

namespace corpus
{
void take(std::string& text);
void take(std::string&& text);
void count(std::int32_t value);

inline void abbreviated(auto&& x)
{
    take(x);   //@ R474
}

inline void constrained(std::integral auto&& x)
{
    count(x);   //@ R474
}

template <typename T>
void never_used(T&& t)
{
    take(t);   //@ R474
}

inline void drive()
{
    std::string        text;
    const std::int32_t number = 0;

    abbreviated(text);
    constrained(number + 1);
}
} // namespace corpus
