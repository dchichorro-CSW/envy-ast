/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_overlapping_copy.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 8.18.1 (R376).
********************************************************************************
*/

/* R376 (8.18.1): an object or subobject copied to an overlapping object.

   Two shapes, and the standard names exactly these two. A member of a union
   copied to a different member of the same union — they overlap by definition.
   And a slice of an array copied over an overlapping slice of the same array with
   memcpy, which fixes no order on the bytes it moves: an element can be
   overwritten before it has been read. memmove is defined for precisely that case
   and is the replacement.

   Mandatory, so no deviation is available. MISRA C says the same thing in Rule
   19.1 — generally, with memmove excepted by name — so one detector answers both.

   Undecidable in general: whether two pointers overlap depends on values nobody
   can see. What is decided here is the case where both arguments name one object
   at constant offsets and the length is constant, which is the shape the
   standard's own example takes. */
#include <array>
#include <cstdint>
#include <cstring>

namespace corpus
{
    union Overlaid //@ R407
    {
        std::int16_t narrow;
        std::int32_t wide;
    };

    void copies_between_members(Overlaid& value)
    {
        value.narrow = value.narrow; // the same member: the exception's own case

        value.wide = value.narrow; //@ R376 R352
    }

    void copies_along_an_array(std::array<std::int16_t, 20>& values)
    {
        // Ten elements moved back by one: the ranges are two bytes apart and
        // twenty bytes long.
        std::memcpy(&values[0], &values[1], 10U * sizeof(values[0])); //@ R303 R376 R467 R352 R352

        // Defined for exactly this case, so the rule does not apply.
        std::memmove(&values[0], &values[1], 10U * sizeof(values[0])); //@ R303 R467 R352 R352

        // And the other way along.
        std::memcpy(&values[1], &values[0], 10U * sizeof(values[0])); //@ R303 R376 R467 R352 R352

        std::memmove(&values[1], &values[0], 10U * sizeof(values[0])); //@ R303 R467 R352 R352

        // Compliant — the two halves do not meet.
        std::memcpy(&values[0], &values[5], 5U * sizeof(values[0])); //@ R303 R467 R352 R352
    }

    void copies_between_arrays(std::array<std::int16_t, 20>& first,
                               std::array<std::int16_t, 20>& second)
    {
        // Two different objects: nothing here says they overlap.
        std::memcpy(&first[0], &second[1], 10U * sizeof(first[0])); //@ R303 R467 R352 R352
    }
} // namespace corpus
