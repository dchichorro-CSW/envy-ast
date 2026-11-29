/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_generic_lambda_body.cpp
* Description: Non-compliant C++ case: generic lambda body.
********************************************************************************
*/

/*
 * Non-compliant — what a generic lambda's body does, asked of each specialization of its
 * call operator, as a function template's instantiations are asked. Until 2026-10-19 a
 * generic lambda was asked only the moved-from walk: each lambda below was reported by
 * nothing where the same body in a non-generic lambda was reported by the rule its marker
 * names — MISRA C++ Rule 0.2.2 for a parameter nothing reads, and for one only a discarded
 * 'if constexpr' branch reads in one of two specializations (the standard's own reading of
 * a parameter whose use varies between instantiations), 11.6.2 for a read before any
 * write, 9.6.5 for a lambda running off its end, 0.0.1 for code after a return, and 18.5.1
 * for a throw out of a noexcept lambda. A moved-from object read was reported before and
 * still is, once.
 *
 * The last lambda is a reading, unmarked on purpose: nothing calls it, so it has no
 * specialization to ask, as a template nothing instantiates has no instantiation.
 */
#include <cstdint>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

namespace corpus
{
std::int32_t unread_parameter(std::int32_t value)
{
    auto pick = [](auto first, auto second) { return first; }; //@ R305
    return pick(value, 2);
}

double read_in_one_specialization(std::int32_t whole, double real)
{
    auto scale = [](auto item, auto factor) { //@ R305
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

std::int32_t read_before_write(std::int32_t value)
{
    auto read = [](auto seed) -> std::int32_t {
        std::int32_t result; //@ R401
        return result + static_cast<std::int32_t>(seed); //@ R402
    };
    return read(value);
}

std::int32_t runs_off_the_end(std::int32_t value)
{
    auto sign = [](auto item) -> std::int32_t { //@ R390
        if (item > 0)
        {
            return 1;
        }
    };
    return sign(value);
}

std::int32_t after_return(std::int32_t value)
{
    auto keep = [](auto item) {
        return item;
        item = 2; //@ R300
    };
    return keep(value);
}

std::int32_t throws_out_of_noexcept(std::int32_t value)
{
    auto checked = [](auto item) noexcept {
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
    auto take = [](auto item) {
        auto taken = std::move(item);
        return item.size() + taken.size(); //@ R475
    };
    return take(text);
}

void never_called()
{
    auto unused = [](auto first, auto second) { return first; };
    static_cast<void>(unused);
}
} // namespace corpus
