/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_casts_and_classes.cpp
* Description: Compliant C++ case: casts and classes.
********************************************************************************
*/

/*
 * Compliant for the chapter 8, 13, 16 and 17 rules above, and for each of them a
 * guard against the obvious over-reach:
 *
 *  - A cast to void is how Rule 0.1.2 says a result is deliberately unwanted, so
 *    Rule 8.2.2 permits the C-style form for it; the named casts carry every
 *    other conversion.
 *  - reinterpret_cast has two exceptions the language defines: an object pointer
 *    to a byte-like pointer, and a pointer to an integer wide enough to hold it.
 *  - typeid applied to a *type*, or to an expression of non-polymorphic class
 *    type, is outside Rule 8.2.9.
 *  - Non-virtual inheritance, a binary operator&, and an ordinary overload
 *    instead of an explicit specialization are all the compliant forms.
 *  - Brace-notation construction is not a functional cast, and neither is
 *    functional notation that resolves to a constructor call.
 *
 * There is no pointer-to-integer cast here, and there cannot be a compliant one:
 * Rule 8.2.7 advises against the conversion outright, and Rule 8.2.8 only says
 * which integer type to use where it is unavoidable. The pair is in
 * nc_cpp_casts.cpp, where 8.2.8 is satisfied and 8.2.7 is still reported.
 */
#include <cstdint>
#include <cstddef>
#include <typeinfo>

namespace corpus
{
class Plain
{
public:
    std::int32_t value = 0;
};

class Base
{
public:
    virtual ~Base() = default;
};

class Derived : public Base
{
};

class Bits
{
public:
    explicit Bits(std::uint32_t initial) : mask(initial)
    {
    }

    std::uint32_t value() const
    {
        return mask;
    }

private:
    std::uint32_t mask;
};

// A symmetrical operator is a non-member, so both operands are treated alike —
// Rule 16.6.1. As a member it would report, which is what the pair in
// nc_cpp_casts_and_classes.cpp shows.
Bits operator&(const Bits& left, const Bits& right)
{
    return Bits{ left.value() & right.value() };
}

template <typename T>
T scale(T value)
{
    return value + value;
}

std::int32_t scale(std::int32_t value)
{
    return value * 2;
}

std::int32_t produce();

void discard_deliberately()
{
    (void)produce();
}

std::int32_t truncate(std::int64_t wide)
{
    return static_cast<std::int32_t>(wide);
}

std::byte* as_bytes(double* values)
{
    // std::byte rather than unsigned char: Rule 8.2.5 permits either, and Rule
    // 6.9.2 forbids writing the name of a standard integer type, so only one of
    // the two spellings satisfies both rules.
    return reinterpret_cast<std::byte*>(values);
}

const char* name_of_type()
{
    return typeid(Base).name();
}

const char* name_of_plain(const Plain& object)
{
    return typeid(object).name();
}

Plain make_plain()
{
    return Plain{ 3 };
}

std::int32_t use_all(std::int32_t n)
{
    Derived   derived;
    Base&     base    = derived;
    const Bits joined = Bits{ 1U } & Bits{ 2U };

    static_cast<void>(base);
    static_cast<void>(joined.value());
    static_cast<void>(make_plain());
    static_cast<void>(name_of_type());
    discard_deliberately();

    return scale(n) + truncate(std::int64_t{4});
}

} // namespace corpus