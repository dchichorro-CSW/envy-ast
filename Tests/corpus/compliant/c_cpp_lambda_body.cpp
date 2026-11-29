/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lambda_body.cpp
* Description: Compliant C++ case: lambda body.
********************************************************************************
*/

/*
 * Compliant — lambdas whose bodies do nothing the rules that read a body report, now that
 * a lambda is asked them: a capture by reference written and one by copy read, which are
 * no parameters; unnamed parameters of a callback and a [[maybe_unused]] one; a reference
 * written through and a const one read; every path returning; a noexcept lambda whose
 * throw is caught inside it; a local written before it is read; a moved-from object given
 * a value again; and a lambda in a function template that reads its parameters,
 * instantiated twice.
 */
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>

namespace corpus
{
std::int32_t captures(std::int32_t value)
{
    std::int32_t total = 0;
    auto add = [&total](std::int32_t item) { total += item; };
    auto read = [value]() -> std::int32_t { return value; };
    add(value);
    return total + read();
}

void callbacks()
{
    auto first = [](std::int32_t, const char*) {};
    auto second = [](std::int32_t item, [[maybe_unused]] const char* name) -> std::int32_t { return item; };
    first(1, "one");
    static_cast<void>(second(2, "two"));
}

std::int32_t references(std::int32_t value)
{
    auto set = [](std::int32_t& item) { item = 1; };
    auto get = [](const std::int32_t& item) -> std::int32_t { return item + 1; };
    set(value);
    return get(value);
}

std::int32_t every_path_returns(std::int32_t value)
{
    auto sign = [](std::int32_t item) -> std::int32_t {
        if (item > 0)
        {
            return 1;
        }
        return 0;
    };
    return sign(value);
}

std::int32_t caught_inside(std::int32_t value)
{
    auto checked = [](std::int32_t item) noexcept -> std::int32_t {
        try
        {
            if (item < 0)
            {
                throw std::invalid_argument("negative");
            }
        }
        catch (const std::invalid_argument&)
        {
            return 0;
        }
        return item;
    };
    return checked(value);
}

std::int32_t written_first()
{
    auto read = []() -> std::int32_t {
        std::int32_t result = 0;
        result = 2; //@ R302
        return result;
    };
    return read();
}

std::size_t given_a_value_again(std::string text)
{
    auto take = [](std::string item) -> std::size_t {
        std::string taken = std::move(item);
        item = "again";
        return item.size() + taken.size();
    };
    return take(text);
}

template <typename T>
std::int32_t in_a_template(T value)
{
    auto sum = [](std::int32_t first, std::int32_t second) -> std::int32_t { return first + second; };
    return sum(static_cast<std::int32_t>(value), 2);
}

std::int32_t instantiates()
{
    return in_a_template(3) + in_a_template(4U);
}
} // namespace corpus
