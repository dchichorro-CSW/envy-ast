/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_moved_from.cpp
* Description: Compliant case for MISRA C++:2023 Rule 28.6.3 (R475).
********************************************************************************
*/

/*
 * R475 compliant — MISRA C++:2023 Rule 28.6.3. Every move here is the last thing
 * done with the object, or the object is given a value again afterwards.
 *
 * Three of these are the cases a detector has to get right, and each is the
 * standard's own:
 *
 *   - assigning to a moved-from object is an exemption, not a use — it is the
 *     documented way to make the object usable again. Note that for a class type
 *     assignment is an *operator call* rather than a built-in operator, which is
 *     what makes it easy to mistake for a read;
 *   - destroying a moved-from object is what has to happen anyway; and
 *   - std::unique_ptr is excepted by name, because a moved-from one is in a
 *     well-defined state: it equals nullptr.
 */
#include <cstdint>
#include <memory>
#include <string>
#include <utility>

namespace corpus
{
struct Holder
{
    std::string text;
};

void consumes(std::string taken);

void moved_and_not_touched_again(std::string given)
{
    consumes(std::move(given));
}

void given_a_value_again(Holder given)
{
    Holder taken;

    taken = std::move(given);
    given = Holder{};

    static_cast<void>(taken.text.size());
    static_cast<void>(given.text.size());
}

std::size_t read_before_the_move(std::string given)
{
    const std::size_t length = given.size();

    consumes(std::move(given));

    return length;
}

bool a_moved_unique_pointer_is_null(std::unique_ptr<std::string> owned)
{
    const std::unique_ptr<std::string> taken = std::move(owned);

    static_cast<void>(taken);

    // Excepted by name: a moved-from unique_ptr compares equal to nullptr, which
    // is a defined state rather than an unspecified one.
    return owned == nullptr;
}

void a_reference_parameter_refilled(Holder& given)
{
    const Holder taken(std::move(given));

    static_cast<void>(taken);

    // The caller's object is given a value again before this function returns, so
    // nothing is left emptied behind their back.
    given = Holder{};
}
} // namespace corpus
