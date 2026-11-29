/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_sequencing.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 4.6.1 (R313).
********************************************************************************
*/

/* R313 (4.6.1): a side effect on a memory location, unsequenced against another
   side effect on it or against a read of it.

   MISRA C says the same thing in Rule 13.2, in the vocabulary of sequence points
   rather than the C++11 memory model, so one detector answers both. Two clauses
   of it are decidable from one syntax tree — an object modified twice, and an
   object modified and read where the read does not contribute to what is stored —
   and so are the volatile and atomic clauses, which count accesses by type rather
   than by object because the order two device registers are read in is unspecified
   and for hardware that can matter.

   **C++17 sequenced several expressions that C leaves unsequenced**, and the
   rule's own note warns that code compliant with it may not work under an earlier
   C++. Assignment orders its right operand before its left, and the shifts and
   subscripting order left before right — so 'a[i] = i++' is undefined in C and
   well defined here. Those three are region boundaries in C++ and not in C, which
   is the only place the shared detector behaves differently. */
#include <cstdint>

namespace corpus
{
    volatile std::uint32_t port_a; //@ R340
    volatile std::uint32_t port_b; //@ R340

    std::int32_t twice_modified(std::int32_t index)
    {
        std::int32_t values[8] = {}; //@ R399

        // Unsequenced in C++17 as well: the operands of '+' may go either way.
        std::int32_t total = index++ + index++; //@ R313

        values[0] = total;

        return values[0];
    }

    std::int32_t modified_and_read(std::int32_t index)
    {
        std::int32_t values[8] = {}; //@ R399

        // The read of 'index' in the second operand does not contribute to what
        // the increment stores, and '+' does not order them.
        std::int32_t total = (index++) + values[index]; //@ R313

        return total;
    }

    // Compliant in C++17, and a finding under C Rule 13.2: assignment sequences its
    // right operand before its left, so the read and the modification cannot race.
    std::int32_t sequenced_by_assignment(std::int32_t index)
    {
        std::int32_t values[8] = {}; //@ R399

        values[index] = index++;

        return values[0];
    }

    // Likewise: the shift operators order their operands left to right.
    std::uint32_t sequenced_by_shift(std::uint32_t shift)
    {
        return shift << (shift++); //@ R302
    }

    // Two assignments to one object, as operands of '+'. C++17 orders the inside of
    // each assignment and nothing orders the two against each other, so this is still
    // undefined — the case the third sequencing branch exists to keep reported.
    std::int32_t two_assignments()
    {
        std::int32_t value = 0;

        return (value = 1) + (value = 2); //@ R313 R377 R377
    }

    std::uint32_t two_device_registers()
    {
        // Two volatile reads in one region: the order the registers are sampled in
        // is unspecified, and for hardware the difference is real.
        return port_a + port_b; //@ R313
    }
} // namespace corpus
