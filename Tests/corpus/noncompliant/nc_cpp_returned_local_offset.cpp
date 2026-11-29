/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local_offset.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2, an address of a local moved by a
 * constant, or an element of a local named by a constant index, that still points to an
 * element of the local: the last element, a chain of moves that comes back within the
 * array, '&a[ j ] + k', an element of a two-dimensional array, through a qualification
 * conversion, by a constant variable and by an enumerator, '&x + 0' and '( &x )[ 0 ]'.
 *
 * Unmarked for R342, beside them: an address moved to or past the end, or before the
 * start -- '&x + 1', 'a + 4' of four elements, 'a - 1', 'a[ 4 ]' and '( &x )[ 1 ]' --
 * points to no element of the local, so what is returned is not a pointer or a
 * reference to it; and an address moved by a constant through a cast to a byte pointer,
 * whose elements are not the array's. Until 2026-10-22 every one of them was reported.
 * An address moved by an amount this build cannot compute, 'a + i', is marked: it is
 * read as '&a[ i ]' is.
 */
#include <cstdint>

namespace corpus
{
    std::int32_t* the_last_element()
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + 3; //@ R342
    }

    std::int32_t* a_chain_back_within()
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + 3 - 2; //@ R342
    }

    std::int32_t* an_element_address_moved()
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return &numbers[1] + 1; //@ R342
    }

    std::int32_t* a_row_moved()
    {
        std::int32_t rows[2][3] = {}; //@ R399

        return rows[1] + 2; //@ R342
    }

    const std::int32_t* through_a_qualification_conversion()
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return static_cast<const std::int32_t*>(numbers) + 1; //@ R342
    }

    std::int32_t* by_a_constant_variable()
    {
        const std::int32_t step       = 1;
        std::int32_t       numbers[2] = { 0, 1 }; //@ R399

        return numbers + step; //@ R342
    }

    std::int32_t* by_an_enumerator()
    {
        enum class Step : std::int32_t
        {
            two = 2
        };
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + static_cast<std::int32_t>(Step::two); //@ R342
    }

    std::int32_t* not_moved_at_all()
    {
        std::int32_t number = 0;

        return &number + 0; //@ R342
    }

    std::int32_t& the_last_element_named()
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers[3]; //@ R342
    }

    std::int32_t& an_address_indexed_by_zero()
    {
        std::int32_t number = 0;

        return (&number)[0]; //@ R342
    }

    std::int32_t* past_the_object()
    {
        std::int32_t number = 0;

        return &number + 1;
    }

    std::int32_t* past_the_last_element()
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + 4;
    }

    std::int32_t* a_chain_past_the_end()
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + 3 + 1;
    }

    std::int32_t* before_the_first_element()
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers - 1; //@ R372
    }

    std::int32_t& an_index_past_the_end()
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers[4];
    }

    std::int32_t& an_address_indexed_by_one()
    {
        std::int32_t number = 0;

        return (&number)[1];
    }

    char* moved_as_bytes()
    {
        std::int32_t number = 0;

        return reinterpret_cast<char*>(&number) + 1;
    }

    std::int32_t* moved_by_an_unknown_amount(std::int32_t step)
    {
        std::int32_t numbers[4] = { 0, 1, 2, 3 }; //@ R399

        return numbers + step; //@ R342
    }
} // namespace corpus
