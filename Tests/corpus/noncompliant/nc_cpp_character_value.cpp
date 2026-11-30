/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_character_value.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.3 (R349).
********************************************************************************
*/

/* R349 (7.0.3): the numeric value behind a character, used in either direction.

   A character type represents a character, not a small integer, and what the
   integer behind it means depends on the encoding — which is outside both the
   program and the language. So the arithmetic is only correct on whichever
   machine the author had in mind.

   Note where the category boundary falls: plain char and the wide character
   types are characters; 'signed char' and 'unsigned char' are spelled to say
   small integer and the rule does not reach them. The standard's own example
   draws the line in the same place. */
#include <cstdint>

namespace corpus
{
    std::int32_t classify(char given, wchar_t wide)
    {
        // Rule does not apply — no conversion, the initializer already has the type.
        const char letter = 'a';
        const char ret    = '\r';

        char       from_integer = 10;  //@ R349
        std::int8_t as_small    = 'a'; //@ R349
        std::uint8_t unsigned_small = '\r'; //@ R349

        // Rule does not apply — signed char has integral category, not character.
        const signed char plain = 11; //@ R346

        char narrowed = static_cast<char>(wide); //@ R349

        char shifted = static_cast<char>(given - '0'); //@ R349 R349 R349

        std::int32_t total = 0;

        if ((given >= '0') && (given <= '9')) //@ R349 R349 R349 R349
        {
            total += 1;
        }

        // Rule does not apply — comparing two operands of the same character type.
        if (given != 'q')
        {
            total += 2;
        }

        if (given == letter)
        {
            total += 4;
        }

        // Rule does not apply — an unevaluated operand computes nothing.
        total += static_cast<std::int32_t>(sizeof(given + 1));

        return total + from_integer + as_small + unsigned_small + plain + //@ R349 R351
               narrowed + shifted; //@ R349 R349
    }
} // namespace corpus
