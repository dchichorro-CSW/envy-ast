/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_try_unmatched_exception.cpp
* Description: Compliant case for MISRA C++:2023 Rules 9.6.5 and 9.6.4 (R390, R389).
********************************************************************************
*/

/*
 * R390 and R389 compliant — MISRA C++:2023 Rules 9.6.5 and 9.6.4 and an exception no
 * handler catches. A try statement whose handlers name a type ends, in Clang's
 * control-flow graph, in a dispatch block with an edge to the exit for the exception
 * that propagates, and the block holds no statement — so until 2026-10-18 it read as
 * running off the end of the function, and every non-void function whose try block
 * throws and whose handlers do not catch everything was reported, the [[noreturn]] one
 * by the other rule. Leaving a function by an exception is not a return. The shapes: a
 * throw statement, throw expressions as an operand of '||' and of '?:', two handlers,
 * nested try statements, and a [[noreturn]] function whose handler goes on to throw.
 */
#include <cstdint>
#include <stdexcept>

namespace corpus
{
bool statement_form(std::int32_t value)
{
    bool result = false;

    try
    {
        if (value < 0)
        {
            throw std::invalid_argument("negative");
        }
        result = true;
    }
    catch (const std::invalid_argument&)
    {
        result = false;
    }

    return result;
}

bool logical_operand(bool enabled, std::int32_t value)
{
    bool result = false;

    try
    {
        result = enabled && ((value >= 0) || (throw std::invalid_argument("negative"), false)); //@ R378
    }
    catch (const std::invalid_argument&)
    {
        result = false;
    }

    return result;
}

bool conditional_operand(bool enabled, std::int32_t value)
{
    bool result = false;

    try
    {
        result = enabled && ((value >= 0) ? true : throw std::invalid_argument("negative"));
    }
    catch (const std::invalid_argument&)
    {
        result = false;
    }

    return result;
}

std::int32_t two_handlers(std::int32_t value)
{
    std::int32_t result = 0;

    try
    {
        if (value < 0)
        {
            throw std::invalid_argument("negative");
        }
        if (value > 100)
        {
            throw std::out_of_range("large");
        }
        result = value;
    }
    catch (const std::invalid_argument&)
    {
        result = -1;
    }
    catch (const std::out_of_range&)
    {
        result = 100;
    }

    return result;
}

bool nested(std::int32_t value)
{
    bool result = false;

    try
    {
        try
        {
            if (value < 0)
            {
                throw std::invalid_argument("negative");
            }
            result = true;
        }
        catch (const std::out_of_range&)
        {
            result = false;
        }
    }
    catch (const std::invalid_argument&)
    {
        result = false;
    }

    return result;
}

[[noreturn]] void always_throws(std::int32_t value)
{
    try
    {
        if (value < 0)
        {
            throw std::invalid_argument("negative");
        }
    }
    catch (const std::out_of_range&)
    {
        throw std::logic_error("range");
    }

    throw std::logic_error("always");
}
} // namespace corpus
