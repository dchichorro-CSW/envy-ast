/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_sequencing.cpp
* Description: Compliant case for MISRA C++:2023 Rule 4.6.1 (R313).
********************************************************************************
*/

/* R313 (4.6.1) compliant: no memory location is touched twice in a stretch of
   expression the language leaves unordered.

   The fix is always the same and the rule's rationale says so: split the
   expression into statements, and each side effect gets a sequence of its own.

   Three of these are compliant because C++17 ordered them, and are worth having
   for that alone: assignment sequences its right operand before its left, and the
   shifts and subscripting order left before right. Under C, and under C++14, the
   first two would be undefined. */
#include <cstdint>

namespace corpus
{
    std::int32_t split_into_statements(std::int32_t index)
    {
        std::int32_t first = index;

        ++index;

        std::int32_t second = index;

        ++index;

        return first + second + index;
    }

    // A read that contributes to the value being stored is what the third clause
    // permits — it is how any read-modify-write is written.
    std::uint32_t read_modify_write(std::uint32_t mask)
    {
        std::uint32_t port = 0xFFU;

        port = port & mask;

        return port;
    }

    // Sequenced since C++17: the right operand of an assignment goes first.
    std::int32_t sequenced_by_assignment(std::int32_t index)
    {
        std::int32_t values[8] = {}; //@ R399

        values[index] = index++;

        return values[0];
    }

    // Sequenced since C++17: the shift operators order left before right.
    std::uint32_t sequenced_by_shift(std::uint32_t shift)
    {
        return shift << (shift++); //@ R302
    }
} // namespace corpus
