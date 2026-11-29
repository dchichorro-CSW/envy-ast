/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_objects.cpp
* Description: Compliant C++ case: objects.
********************************************************************************
*/

/*
 * Compliant for the object, enumeration and class rules above, and a guard for
 * each of the exceptions they carry:
 *
 *  - constexpr and const objects are outside Rules 6.7.1 and 6.7.2, because
 *    nothing can change them and their initialization happens during translation.
 *  - nullptr is the one spelling of the null pointer constant Rule 7.11.1 wants.
 *  - A structured binding introduces several names through a single declarator,
 *    which Rule 10.0.1 permits.
 *  - An enumeration whose enumerators all take their default values needs no
 *    explicit underlying type (Rule 10.2.1's exception), and an unscoped one
 *    declared as a class member is outside Rule 10.2.2 — Holder::Kind is both.
 *    Note there is no unscoped enumeration at namespace scope here, and there
 *    cannot be: Rule 10.2.2 forbids it outright, so the member form is the only
 *    place the exception applies.
 *  - std::array carries its own size, so it is not a variable of array type; a
 *    const char array initialized from a string literal is the exception Rule
 *    11.3.1 allows.
 *  - A class whose data is all private, and one whose data is all public, are the
 *    two designs Rule 14.1.1 asks a class to choose between.
 *  - An explicit constructor and an explicit conversion operator remain available
 *    where they are asked for by name.
 */
#include <array>
#include <cstdint>
#include <utility>

namespace corpus
{
constexpr std::int32_t limit    = 16;
const std::uint32_t    all_bits = 0xFFFFFFFFU;
const char             banner[] = "ready";

enum class Mode : std::uint8_t
{
    idle = 0,
    busy = 1
};

class Holder
{
public:
    explicit Holder(std::int32_t value) : held(value)
    {
    }

    explicit operator std::int32_t() const
    {
        return held;
    }

    std::int32_t value() const
    {
        return held;
    }

    enum Kind
    {
        simple,
        compound
    };

private:
    std::int32_t held;
};

struct Point
{
    std::int32_t x;
    std::int32_t y;
};

std::int32_t* find_nothing()
{
    return nullptr;
}

bool is_null(const std::int32_t* p)
{
    return p == nullptr;
}

std::int32_t sum_of(const std::array<std::int32_t, 4>& samples)
{
    std::int32_t total = 0;

    for (std::int32_t sample : samples)
    {
        total = total + sample;
    }

    return total;
}

std::int32_t use_all()
{
    const Point            point{ 1, 2 };
    const auto [px, py] = point;
    const Holder           holder{ 3 };
    constexpr std::int32_t local_limit = 4;
    const Mode             mode        = Mode::busy;

    return px + py + holder.value() + local_limit + limit +
           static_cast<std::int32_t>(all_bits) + static_cast<std::int32_t>(mode) +
           static_cast<std::int32_t>(Holder::compound);
}

} // namespace corpus