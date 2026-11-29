/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_initializers.cpp
* Description: Compliant case for MISRA C++:2023 Rules 11.6.1 and 6.8.4 (R401, R344).
********************************************************************************
*/

/*
 * R401 / R344 compliant — MISRA C++:2023 Rules 11.6.1 and 6.8.4.
 *
 * Two of 11.6.1's three exemptions are here: a variable of class type, which its
 * default constructor initializes, and a parameter, which its argument does. The
 * third — static or thread storage duration — cannot be demonstrated compliantly,
 * because a mutable local with static storage duration breaches Rule 6.7.1; it is
 * asserted in the non-compliant file beside that finding.
 *
 * The interesting compliant form is the third function. Where the value is not
 * available at the point of definition, the answer the rule's rationale gives is
 * to compute it — with a conditional expression, or with an immediately invoked
 * lambda where the computation needs statements — rather than to define the
 * variable empty and fill it in later.
 *
 * For 6.8.4, both appropriate ref-qualifications: '&' on its own, and 'const &'
 * paired with the '&&' overload that a temporary binds to instead.
 */
#include <cstdint>
#include <string>

namespace corpus
{
std::int32_t clamp_to(std::int32_t value, std::int32_t low);

std::int32_t initialized_where_defined(std::int32_t given, std::int32_t low)
{
    const std::int32_t value = clamp_to(given, low);

    return value;
}

std::size_t exempt_kinds(std::int32_t given)
{
    // Class type: the default constructor is the initialization.
    const std::string text;

    static_cast<void>(given);

    return text.size();
}

std::int32_t computed_at_the_definition(bool taken, std::int32_t given)
{
    const std::int32_t simple = taken ? 42 : -1;

    // Where the computation needs statements, an immediately invoked lambda keeps
    // the definition and the value together — the rationale names this idiom.
    const std::int32_t involved = [&]()
    {
        if (given > 10)
        {
            return given * 2;
        }

        return given + 1;
    }();

    return simple + involved;
}

class LvalueQualified
{
public:
    std::int32_t& value() &
    {
        return held;
    }

private:
    std::int32_t held = 0;
};

class PairedOverloads
{
public:
    std::int32_t const& value() const&
    {
        return held;
    }

    // The overload a temporary binds to, which is what makes the 'const &' form
    // appropriate.
    std::int32_t value() &&
    {
        return held;
    }

private:
    std::int32_t held = 0;
};
} // namespace corpus
