/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_function_decay_manipulators.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.11.3 (R355).
********************************************************************************
*/

/*
 * R355 compliant — MISRA C++:2023 Rule 7.11.3 over a function passed to a parameter
 * of pointer-to-function type. The amplification permits the conversion in an
 * assignment to an object of that type, and the standard's own example reads a
 * parameter as such an object: it marks `std::cout << std::boolalpha` compliant for
 * exactly that reason. A stream manipulator is a function and the stream's operator
 * takes a pointer to one, so every manipulator below is the example's shape — and
 * std::hex is the manipulator of the standard's own Rule 30.0.2 example.
 *
 * Until 2026-10-18 each of them was reported.
 */
#include <cstdint>
#include <iostream>

namespace corpus
{
void writes_with_manipulators(const std::int32_t value, const bool flag)
{
    std::cout << std::boolalpha << flag << std::noboolalpha;
    std::cout << std::hex << value << std::dec;
    std::cout << value << std::endl;
    std::cout << std::flush;
}
} // namespace corpus
