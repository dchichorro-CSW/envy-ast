/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_try_handler_returns.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 9.6.5 and 9.6.4 (R390, R389).
********************************************************************************
*/

/*
 * R390 and R389 non-compliant — MISRA C++:2023 Rules 9.6.5 and 9.6.4 beside a try
 * statement whose handlers do not catch everything. The edge an uncaught exception
 * takes out of the function is not a return, and passing over it must not pass over
 * the paths that are: a handler that runs off the end of a non-void function, an inner
 * handler that falls through to the end of an outer try block, and a [[noreturn]]
 * function whose handler lets it return.
 */
#include <cstdint>
#include <stdexcept>

namespace corpus
{
std::int32_t handler_falls_off(std::int32_t value) //@ R390
{
    try
    {
        if (value < 0)
        {
            throw std::invalid_argument("negative");
        }
        return value;
    }
    catch (const std::invalid_argument&)
    {
    }
}

std::int32_t inner_handler_falls_off(std::int32_t value) //@ R390
{
    try
    {
        try
        {
            if (value < 0)
            {
                throw std::invalid_argument("negative");
            }
            return value;
        }
        catch (const std::invalid_argument&)
        {
        }
    }
    catch (const std::out_of_range&)
    {
        return 0;
    }
}

[[noreturn]] void handler_returns(std::int32_t value) //@ R389
{
    try
    {
        if (value < 0)
        {
            throw std::invalid_argument("negative");
        }
    }
    catch (const std::invalid_argument&)
    {
        return;
    }

    throw std::logic_error("always");
}
} // namespace corpus
