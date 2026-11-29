/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lambda_body.cpp
* Description: Non-compliant C++ case: lambda body.
********************************************************************************
*/

/*
 * Non-compliant — what a lambda's body does, asked of it as of a function's. A closure's
 * call operator is implicit code the traversal never visits, so until 2026-10-19 a
 * lambda was asked only Rules 28.6.3's moved-from walk and 30.0.2 of what a body does:
 * each lambda below was reported by nothing where the same body in a function was
 * reported by the rule its marker names — MISRA C++ Rule 0.2.2 for a parameter nothing
 * reads (in a lambda of a function template, once, and in an outer lambda around an
 * inner one), 10.1.1 for a reference nothing writes through, 0.0.1 for code after a
 * return, 11.6.2 for a read before any write, 9.6.5 for a lambda running off its end,
 * and 18.5.1 for a throw out of a noexcept lambda. Rule 28.6.3's two shapes, a
 * moved-from object read and a caller's object left moved from, were reported before
 * through the moved-from walk and still are, once each.
 *
 * The last lambda is generic. It was once left unmarked, when no generic lambda was
 * asked these rules; now its specializations are asked, as a function template's
 * instantiations are, and its unread parameter is reported.
 */
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>

namespace corpus
{
std::int32_t unread_parameter(std::int32_t value)
{
    auto pick = [](std::int32_t first, std::int32_t second) -> std::int32_t { return first; }; //@ R305
    return pick(value, 2);
}

std::int32_t read_only_reference(std::int32_t value)
{
    auto next = [](std::int32_t& item) -> std::int32_t { return item + 1; }; //@ R392
    return next(value);
}

std::int32_t after_return(std::int32_t value)
{
    auto keep = [](std::int32_t item) -> std::int32_t {
        return item;
        item = 2; //@ R300
    };
    return keep(value);
}

std::int32_t read_before_write()
{
    auto read = []() -> std::int32_t {
        std::int32_t result; //@ R401
        return result; //@ R402
    };
    return read();
}

std::int32_t runs_off_the_end(std::int32_t value)
{
    auto sign = [](std::int32_t item) -> std::int32_t { //@ R390
        if (item > 0)
        {
            return 1;
        }
    };
    return sign(value);
}

std::int32_t throws_out_of_noexcept(std::int32_t value)
{
    auto checked = [](std::int32_t item) noexcept -> std::int32_t {
        if (item < 0)
        {
            throw std::invalid_argument("negative"); //@ R433
        }
        return item;
    };
    return checked(value);
}

std::size_t moved_then_read(std::string text)
{
    auto take = [](std::string item) -> std::size_t {
        std::string taken = std::move(item);
        return item.size() + taken.size(); //@ R475
    };
    return take(text);
}

void caller_left_moved(std::string& text)
{
    auto take = [](std::string& item) {
        std::string taken = std::move(item); //@ R475
    };
    take(text);
}

template <typename T>
std::int32_t in_a_template(T value)
{
    auto pick = [](std::int32_t first, std::int32_t second) -> std::int32_t { return first; }; //@ R305
    return pick(static_cast<std::int32_t>(value), 2);
}

std::int32_t instantiates()
{
    return in_a_template(3) + in_a_template(4U);
}

std::int32_t outer_and_inner(std::int32_t value)
{
    auto outer = [](std::int32_t first, std::int32_t second) -> std::int32_t { //@ R305
        auto inner = [first]() -> std::int32_t { return first; };
        return inner();
    };
    return outer(value, 2);
}

std::int32_t generic_reading(std::int32_t value)
{
    auto pick = [](auto first, auto second) { return first; }; //@ R305
    return pick(value, 2);
}
} // namespace corpus
