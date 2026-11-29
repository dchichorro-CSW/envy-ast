/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_declarator_forms.cpp
* Description: Compliant case for MISRA C++:2023 Rules 6.0.1 and 7.11.2 (R326, R354).
********************************************************************************
*/

/*
 * R326 / R354 compliant — MISRA C++:2023 Rules 6.0.1 and 7.11.2.
 *
 * For 6.0.1: braces instead of parentheses, which is what the rule's own note
 * recommends, and no function declared inside a block. A lambda is outside the
 * rule — it is an object of closure type, not a function declaration.
 *
 * The two parenthesised declarators here are the ones that must stay silent: a
 * pointer to function and a pointer to array *need* their parentheses, and
 * telling those from a redundant pair is the whole difficulty of that rule's
 * second half.
 *
 * For 7.11.2 only two of the four compliant answers can appear here. A type that
 * carries its own length, and a string literal, which the standard excepts
 * because it ends in a sentinel. The other two — a reference to an array of
 * fixed size, and a template deducing the bound — need a C-style array to pass,
 * and Rule 11.3.1 advises against declaring one at all. They are asserted in the
 * non-compliant file instead, beside the Rule 11.3.1 finding they cannot avoid.
 */
#include <array>
#include <cstddef>
#include <cstdint>

namespace corpus
{
class Widget
{
};

void by_carried_length(const std::array<std::int32_t, 4>& values);

void log(char const* text);

void keep(const Widget& built, std::int32_t copy, std::int32_t (*operation)(std::int32_t),
          std::int32_t (*rows)[4]);

void unambiguous_declarations(std::int32_t given)
{
    Widget             built{};
    const std::int32_t copy      = given;
    auto               increment = [](std::int32_t value) { return value + 1; };

    // Parenthesised, and necessarily so: without the parentheses the first
    // declares a function returning a pointer, and the second an array of
    // pointers. Neither is what this rule is about.
    std::int32_t (*operation)(std::int32_t)      = nullptr;
    std::int32_t (*rows)[4]                      = nullptr;

    keep(built, copy, operation, rows);
    static_cast<void>(increment(given));
}

void lengths_that_survive_the_call()
{
    const std::array<std::int32_t, 4> carried = {};

    by_carried_length(carried);

    log("Hello");
}
} // namespace corpus
