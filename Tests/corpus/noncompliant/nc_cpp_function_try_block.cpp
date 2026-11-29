/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_function_try_block.cpp
* Description: Non-compliant C++ case: function try block.
********************************************************************************
*/

/*
 * Non-compliant — what a function-try-block's body does, asked of it as of any other
 * body. Until 2026-10-18 VisitFunctionDecl left a definition whose body was not a
 * compound statement before any check that reads a body, and a function-try-block's
 * body is the try statement: each function below was reported by nothing, where the
 * same body written inside braces was reported by the rule its marker names — MISRA
 * C++ Rule 9.6.5 for a handler that runs off the end, 9.6.4 for a [[noreturn]] one,
 * 8.2.10 for a call to itself, 0.2.2 for a parameter nothing reads, 10.1.1 for a
 * reference nothing writes through, 0.0.1 for code after a return, 11.6.2 for a read
 * before any write, 30.0.2 for a read after a write on a file stream, and 28.6.3 for
 * a moved-from object read and a caller's object left moved from.
 */
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace corpus
{
std::int32_t handler_runs_off(std::int32_t value) //@ R390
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

[[noreturn]] void handler_returns(std::int32_t value) //@ R389
try
{
    if (value < 0)
    {
        throw std::invalid_argument("negative");
    }
    throw std::logic_error("always");
}
catch (const std::invalid_argument&)
{
}

std::int32_t calls_itself(std::int32_t value) //@ R368
try
{
    return (value > 0) ? calls_itself(value - 1) : 0;
}
catch (...)
{
    return 0;
}

std::int32_t unread_parameter(std::int32_t value, std::int32_t unused) //@ R305
try
{
    return value;
}
catch (...)
{
    return 0;
}

std::int32_t read_only_reference(std::int32_t& value) //@ R392
try
{
    return value + 1;
}
catch (...)
{
    return 0;
}

std::int32_t after_return(std::int32_t value)
try
{
    return value;
    value = 2; //@ R300
}
catch (...)
{
    return 0;
}

std::int32_t read_before_write()
try
{
    std::int32_t result; //@ R401
    return result; //@ R402
}
catch (...)
{
    return 0;
}

void read_after_write()
try
{
    std::fstream file{ "direction.txt" };
    std::int32_t item = 0;
    file << 1;
    file >> item; //@ R478
}
catch (...)
{
}

std::size_t moved_then_read(std::string text)
try
{
    std::string taken = std::move(text);
    return text.size() + taken.size(); //@ R475
}
catch (...)
{
    return 0U;
}

void caller_left_moved(std::string& text)
try
{
    std::string taken = std::move(text); //@ R475
}
catch (...)
{
}
} // namespace corpus
