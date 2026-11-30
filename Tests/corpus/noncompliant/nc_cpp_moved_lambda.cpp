/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_moved_lambda.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.6.3 (R475).
********************************************************************************
*/

/*
 * R475 non-compliant — MISRA C++:2023 Rule 28.6.3 where a lambda uses an object that
 * may have been moved from at the point it is written: a capture by copy copies the
 * object there, explicitly or by default, and so does an init-capture's initializer.
 * Each copy reads whatever the move left behind, on the same pass or on the next one
 * round a loop -- and so does moving the object again on the next pass.
 */
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace corpus
{
bool        more();
std::string next();
void        keep(std::string&& given);

std::size_t copied_explicitly(std::string s)
{
    keep(std::move(s));

    const auto size_of = [s]() { return s.size(); }; //@ R475

    return size_of();
}

std::size_t copied_by_default(std::string s)
{
    keep(std::move(s));

    const auto size_of = [=]() { return s.size(); }; //@ R475 R358

    return size_of();
}

std::size_t copied_by_init_capture(std::string s)
{
    keep(std::move(s));

    const auto size_of = [copy = s]() { return copy.size(); }; //@ R475

    return size_of();
}

std::size_t copied_round_the_loop(std::vector<std::string>& out)
{
    std::string s     = next();
    std::size_t total = 0U;

    while (more())
    {
        const auto size_of = [s]() { return s.size(); }; //@ R475

        total += size_of();
        out.push_back(std::move(s));            //@ R475
    }

    return total;
}
} // namespace corpus
