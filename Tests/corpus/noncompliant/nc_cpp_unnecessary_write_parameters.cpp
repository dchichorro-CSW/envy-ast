/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_parameters.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1, parameters. The value a caller passes
 * may go unobserved, but replacing it before anything reads it, on every path, is
 * reported where it is replaced -- once per place that does it. A loop whose first test
 * certainly holds is entered, so a parameter its body overwrites on the first pass is
 * among them; the test is judged in the type the comparison is made in. A value written
 * to a parameter in the body is a value like any other.
 */
#include <cstdint>

namespace corpus
{
struct Corner
{
    std::int32_t x;
    std::int32_t y;
};

std::int32_t produce(std::int32_t seed);
bool decide();
void consume(std::int32_t value);

std::int32_t replaced_first(std::int32_t value)
{
    value = produce(1); //@ R302
    return value;
}

std::int32_t replaced_in_both_arms(std::int32_t value)
{
    if (decide())
    {
        value = 1; //@ R302
    }
    else
    {
        value = 2; //@ R302
    }

    return value;
}

std::int32_t replaced_on_first_pass(std::int32_t value)
{
    for (std::int32_t pass = 0; pass < 4; ++pass)
    {
        value = pass; //@ R302
        consume(value);
    }

    return 0;
}

std::uint32_t replaced_on_first_pass_unsigned(std::uint32_t value)
{
    for (std::uint32_t pass = 0U; pass < 4U; ++pass)
    {
        value = pass; //@ R302
        consume(static_cast<std::int32_t>(value));
    }

    return 0U;
}

void incremented_at_the_end(std::int32_t value)
{
    consume(value);
    value++; //@ R302
}

std::int32_t whole_record_replaced(Corner corner)
{
    corner = Corner{ 1, 2 }; //@ R302
    return corner.x;
}
} // namespace corpus
