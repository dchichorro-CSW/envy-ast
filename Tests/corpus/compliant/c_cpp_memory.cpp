/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_memory.cpp
* Description: Compliant C++ case: memory.
********************************************************************************
*/

/*
 * Compliant for the allocation, ownership and library rules above, and a guard
 * for each way they could over-reach:
 *
 *  - std::make_unique and std::make_shared allocate and take ownership in one
 *    step, so Rules 21.6.2 and 23.11.1 are both satisfied and neither new nor a
 *    raw-pointer constructor appears.
 *  - A container manages its own storage; nothing here allocates by hand.
 *  - **std::remove the algorithm is not remove the file-deleting function**, even
 *    though the two share a name and a namespace. Its result is passed to erase,
 *    which is what Rule 28.6.4 asks for, and reporting it as a forbidden I/O
 *    function was a real defect this file now guards against.
 *  - A functional-notation *construction* is not a cast, so Rule 8.2.2 does not
 *    apply to it — the second guard this file carries.
 *  - The classification the project needs is written out rather than taken from
 *    <cctype>, whose functions carry a precondition on their argument.
 */
#include <algorithm>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace corpus
{
class Widget
{
public:
    explicit Widget(std::int32_t value) : held(value)
    {
    }

    std::int32_t value() const
    {
        return held;
    }

private:
    std::int32_t held;
};

std::unique_ptr<Widget> make_widget(std::int32_t value)
{
    return std::make_unique<Widget>(value);
}

std::shared_ptr<Widget> share_widget(std::int32_t value)
{
    return std::make_shared<Widget>(value);
}

void remove_zeroes(std::vector<std::int32_t>& values)
{
    const auto end = std::remove(values.begin(), values.end(), 0);

    // erase returns an iterator, and Rule 0.1.2 wants every returned value used —
    // a cast to void is how it says the value is deliberately not wanted. Note the
    // difference from Rule 28.6.4, where a cast to void would *not* excuse
    // dropping the result: there, dropping it means the code does nothing.
    static_cast<void>(values.erase(end, values.end()));
}

bool has_none(const std::vector<std::int32_t>& values)
{
    return values.empty();
}

bool is_a_digit(char c)
{
    // Not '( c >= '0') && ( c <= '9' )': that promotes both characters to int and
    // asks what number each one has, which Rule 7.0.3 refuses and the standard's
    // own example spells out. char_traits answers the ordering question without
    // exposing the value.
    using Traits = std::char_traits<char>;

    return !Traits::lt(c, '0') && !Traits::lt('9', c);
}

std::int32_t total(const std::vector<std::int32_t>& values)
{
    std::int32_t sum = 0;

    for (std::int32_t value : values)
    {
        sum = sum + value;
    }

    return sum;
}

} // namespace corpus