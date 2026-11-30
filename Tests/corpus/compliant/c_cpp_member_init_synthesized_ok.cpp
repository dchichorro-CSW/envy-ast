/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_member_init_synthesized_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 15.1.4 (R420).
********************************************************************************
*/

/*
 * R420 compliant — MISRA C++:2023 Rule 15.1.4 over the constructors the language
 * synthesizes, where every one of them initializes every member:
 *
 *   - a defaulted default constructor over members that each carry a default member
 *     initializer or have a type with a constructor of its own -- an array of such a
 *     type included, each element being constructed;
 *   - a defaulted copy or move constructor, which initializes each member from its
 *     source;
 *   - a defaulted default constructor the language deletes, because a member is a
 *     reference with no initializer: it constructs nothing at all, and neither does
 *     the implicit one of a class with a const member;
 *   - an instantiation whose member type has a constructor;
 *   - a class that declares a constructor of its own, and so has no implicit one --
 *     and whose array of strings that constructor does not name is constructed
 *     element by element all the same.
 *
 * An array member of a class type was reported as left unset until 2026-10-17, from
 * a constructor somebody wrote as well as from these: its element runs a constructor.
 */
#include <cstdint>
#include <string>

namespace corpus
{
struct Labelled
{
    Labelled() = default;

    std::string  label;
    std::string  aliases[2];
    std::int32_t count = 0;
};

struct Copied
{
    explicit Copied(std::int32_t start) : value{ start } {}
    Copied(Copied const& other) = default;
    Copied(Copied&& other)      = default;

    std::int32_t value;
};

struct Bound
{
    Bound() = default;

    std::int32_t& target;
    std::int32_t  extra;
};

class Fixed
{
public:
    std::int32_t total() const;

private:
    const std::int32_t limit;
    std::int32_t       spare;
};

template <typename T>
struct Slot
{
    Slot() = default;

    T value;
};

class Configured
{
public:
    explicit Configured(std::int32_t start) : current{ start } {}

private:
    std::int32_t current;
    std::string  names[3];
};

std::int32_t use_them()
{
    const Labelled          labelled;
    const Copied            copied{ 1 };
    const Copied            again{ copied };
    const Slot<std::string> text;
    const Configured        configured{ 2 };

    static_cast<void>(text);
    static_cast<void>(configured);

    return labelled.count + again.value;
}
} // namespace corpus
