/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_function_try_block.cpp
* Description: Compliant C++ case: function try block.
********************************************************************************
*/

/*
 * Compliant — function-try-blocks whose bodies do nothing the rules that read a body
 * report, beside the non-compliant file's shapes: every handler returns or throws
 * again, a [[noreturn]] function's handler throws, a parameter read only in a
 * handler, a constructor whose parameter is read only by its member initializer and
 * whose handler rethrows by running off its end, a handler the try block cannot throw
 * to, a reference written through, a local written before it is read, a file stream
 * positioned between a write and a read, and a moved-from object given a value again.
 * Since 2026-10-18 each body is asked what it does; before, none was asked at all.
 */
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace corpus
{
std::int32_t every_handler_returns(std::int32_t value)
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
    return 0;
}

std::int32_t handler_throws_again(std::int32_t value)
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
    throw;
}

[[noreturn]] void never_returns(std::int32_t value)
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
    throw std::logic_error("negative");
}

std::int32_t read_in_handler(std::int32_t value, std::int32_t fallback)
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
    return fallback;
}

class Holder
{
public:
    explicit Holder(std::int32_t value);

private:
    std::int32_t kept;
};

Holder::Holder(std::int32_t value)
try : kept(value)
{
}
catch (...)
{
}

std::int32_t no_throw_reaches(std::int32_t value)
try
{
    return value;
}
catch (...)
{
    return 0;
}

void written_through(std::int32_t& value)
try
{
    value = 1;
}
catch (...)
{
}

std::int32_t written_first()
try
{
    std::int32_t result = 0;
    result = 2; //@ R302
    return result;
}
catch (...)
{
    return 0;
}

void positioned_between()
try
{
    std::fstream file{ "direction.txt" };
    std::int32_t item = 0;
    file << 1;
    static_cast<void>(file.seekg(0));
    file >> item;
}
catch (...)
{
}

std::size_t given_a_value_again(std::string text)
try
{
    std::string taken = std::move(text);
    text = "again";
    return text.size() + taken.size();
}
catch (...)
{
    return 0U;
}
} // namespace corpus
