/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_moved_from.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 28.6.3 (R475).
********************************************************************************
*/

/*
 * R475 non-compliant — MISRA C++:2023 Rule 28.6.3. An object must not be used
 * while it may have been moved from.
 *
 * What a moved-from object holds is, for most types, only "valid but
 * unspecified": the move was entitled to take its contents and nothing says
 * what is left. Reading it is not undefined behaviour — which is exactly why it
 * survives testing. The value is simply not the one the author believed was
 * there.
 *
 * Three ways in, all named by the amplification: std::move, std::forward, and a
 * static_cast to an rvalue reference, which is what the other two are underneath.
 */
#include <cstdint>
#include <string>
#include <utility>

namespace corpus
{
struct Holder
{
    std::string text;
};

std::size_t read_after_move(std::string given)
{
    const std::string taken = std::move(given);

    static_cast<void>(taken);

    return given.size();                        //@ R475
}

std::size_t read_after_a_cast(std::string given)
{
    // The same act written out. A cast to an rvalue reference is what std::move
    // performs, so it leaves the object in the same state.
    const std::string taken = static_cast<std::string&&>(given);

    static_cast<void>(taken);

    return given.size();                        //@ R475
}

void copied_after_move(std::string given)
{
    const std::string taken = std::move(given);
    const std::string copy  = given;            //@ R475

    static_cast<void>(taken);
    static_cast<void>(copy);
}

void empties_the_callers_object(Holder& given)
{
    // The caller still owns this object and has been given no reason to expect it
    // to have been emptied. Nothing at the call site says so.
    const Holder taken(std::move(given));       //@ R475

    static_cast<void>(taken);
}

void consumes(std::string const& kept, std::int32_t length);
std::int32_t measure(std::string&& taken);

void moved_and_read_in_one_expression(std::string given)
{
    // Nothing fixes the order in which the operands are evaluated, so there is a
    // permitted order in which the first argument is read after the move.
    consumes(given, measure(std::move(given))); //@ R475
}
} // namespace corpus
