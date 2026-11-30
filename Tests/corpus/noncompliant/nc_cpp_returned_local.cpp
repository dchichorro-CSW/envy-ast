/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2. A function must not hand back
 * a reference or a pointer to one of its own automatic objects: the object is
 * destroyed as the function returns, so the caller is left addressing storage
 * that no longer holds anything.
 *
 * Mandatory, so no deviation is available against it.
 *
 * The four shapes the amplification names are all here — the address of a local,
 * a reference to a local, a by-value parameter (an automatic object like any
 * other), and a returned lambda whose capture reaches into the dead frame — plus
 * the throw that leaves the function, which counts as a return.
 */
#include <cstdint>

namespace corpus
{
std::int32_t* address_of_a_local()
{
    std::int32_t x = 99;

    return &x;                              //@ R342
}

std::int32_t* address_of_a_parameter(std::int32_t y)
{
    return &y;                              //@ R342
}

std::int32_t& reference_to_a_local()
{
    std::int32_t x = 99;

    return x;                               //@ R342
}

std::int32_t& reference_to_a_parameter(std::int32_t y)
{
    return y;                               //@ R342
}

std::int32_t* element_of_a_local_array()
{
    std::int32_t values[4] = { 0, 1, 2, 3 };  //@ R399

    return &values[2];                      //@ R342
}

void throws_an_address()
{
    std::int32_t x = 0;

    throw &x;                               //@ R342 R427
}

void throw_caught_in_this_function()
{
    // R427 only, and deliberately: a throw this function catches never leaves the
    // frame, so Rule 6.8.2 does not apply to it. This is the only place the
    // exemption can be asserted, because throwing a pointer breaches Rule 18.1.1
    // whether or not the object outlives the throw.
    try
    {
        std::int32_t x = 0;

        throw &x;                           //@ R427
    }
    catch (...)
    {
    }
}

auto lambda_capturing_by_reference()
{
    std::int32_t x = 42;

    return [&x]() { return x; };            //@ R342
}

auto lambda_capturing_an_address()
{
    std::int32_t x = 42;

    return [p = &x]() { return *p; };       //@ R342
}
} // namespace corpus
