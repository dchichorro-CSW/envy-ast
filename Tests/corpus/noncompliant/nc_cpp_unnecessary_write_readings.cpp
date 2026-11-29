/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_readings.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1, the readings this detector
 * takes, each one reversible by name:
 *
 *   R302-D1  a read cast to void, or discarded, reads the value and does not observe it,
 *            so a result kept only to be cast away is reported -- the compliant form is
 *            a call cast to void;
 *   R302-D2  a placeholder initialization every path overwrites or abandons is reported;
 *   R302-D3  [[maybe_unused]] lets an object's value go unobserved, and does not let it be
 *            overwritten unread;
 *   R302-D5  the loop clause is read as the letter has it: a value reaching a loop's end
 *            -- the value of a loop never entered included -- is observed when the object
 *            is observed in the loop; and an object a for statement's first clause
 *            declares lives across its passes and is taken as created outside them;
 *   R302-D9  a loop's first test is judged in the type the comparison is made in, and a
 *            loop it shows may not be entered keeps its zero-trip path;
 *   R302-D8  a template's code is reported only where every instantiation the unit made
 *            agrees.
 *
 * And an assignment whose value is used is not reported however its own expression is
 * judged, beside Rule 8.18.2's finding on it.
 */
#include <cstdint>
#include <string>

namespace corpus
{
std::int32_t produce(std::int32_t seed);
bool decide();
void consume(std::int32_t value);

void kept_to_be_cast_away()
{
    const std::int32_t status = produce(1); //@ R302
    static_cast<void>(status);
}

void kept_to_be_discarded()
{
    std::int32_t status = produce(2); //@ R302
    status;
}

std::int32_t placeholder_abandoned()
{
    std::int32_t found = -1; //@ R302

    if (decide())
    {
        return 0;
    }

    found = produce(3);
    return found;
}

void maybe_unused_overwritten()
{
    [[maybe_unused]] std::int32_t traced = produce(4);
    traced = produce(5); //@ R302
    consume(traced);
    traced = produce(6);
}

std::int32_t zero_trip_value(std::int32_t limit)
{
    std::int32_t last = 0;

    for (std::int32_t index = 0; index < limit; ++index)
    {
        consume(last);
        last = index;
    }

    return 0;
}

void declared_by_the_loop(std::int32_t limit)
{
    for (std::int32_t index = 0, carry = 0; index < limit; ++index) //@ R384 R391
    {
        consume(carry);
        carry = index;
    }
}

std::int32_t first_test_in_unsigned(std::int32_t kept)
{
    for (std::int32_t index = -1; index < 10U; ++index) //@ R351
    {
        kept = 10;
        ++kept;
    }

    return kept;
}

template <typename T>
T pick(const T& first, const T& second, bool choose)
{
    T result = first;

    if (choose)
    {
        result = second;
    }
    else
    {
        result = first;
    }

    return result;
}

std::int32_t instantiations_disagree(bool choose)
{
    const std::string word = pick<std::string>("left", "right", choose);
    return pick<std::int32_t>(1, 2, choose) + static_cast<std::int32_t>(word.size());
}

std::int32_t value_used(std::int32_t seed)
{
    std::int32_t value; //@ R401

    if ((value = produce(seed)) != 0) //@ R377
    {
        return 1;
    }

    return 0;
}

std::int32_t chained()
{
    std::int32_t first;  //@ R401
    std::int32_t second; //@ R401
    first = second = produce(2); //@ R377
    return first + second;
}
} // namespace corpus
