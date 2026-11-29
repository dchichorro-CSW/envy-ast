/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_generic_lambda_body.cpp
* Description: Compliant C++ case: generic lambda body.
********************************************************************************
*/

/*
 * Compliant — generic lambdas whose specializations do nothing the rules that read a body
 * report, now that each specialization is asked them: parameters every specialization
 * reads; a parameter whose use varies between specializations declared [[maybe_unused]], as
 * Rule 0.2.2's rationale says; an unnamed parameter; a reference only read, which Rule
 * 10.1.1's exception for a template's parameters leaves alone, a specialization being an
 * instantiation; every path returning; a noexcept lambda whose throw it catches; and a
 * moved-from object given a value again.
 */
#include <cstdint>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

namespace corpus
{
std::int32_t every_specialization_reads(std::int32_t value, std::int64_t wide)
{
    auto sum = [](auto first, auto second) { return first + second; };
    return sum(value, 2) + static_cast<std::int32_t>(sum(wide, 3));
}

double varies_with_maybe_unused(std::int32_t whole, double real)
{
    auto scale = [](auto item, [[maybe_unused]] auto factor) {
        if constexpr (std::is_floating_point_v<decltype(item)>)
        {
            return item * factor;
        }
        else
        {
            return item;
        }
    };
    return static_cast<double>(scale(whole, 2)) + scale(real, 2.0);
}

std::int32_t unnamed_and_references(std::int32_t value)
{
    auto second_only = [](auto, auto item) { return item; };
    auto next = [](auto& item) { return item + 1; };
    return second_only(1, value) + next(value);
}

std::int32_t every_path_returns(std::int32_t value)
{
    auto sign = [](auto item) -> std::int32_t {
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
    auto checked = [](auto item) noexcept -> std::int32_t {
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

std::size_t given_a_value_again(std::string text)
{
    auto take = [](auto item) {
        auto taken = std::move(item);
        item = "again";
        return item.size() + taken.size();
    };
    return take(text);
}
} // namespace corpus
