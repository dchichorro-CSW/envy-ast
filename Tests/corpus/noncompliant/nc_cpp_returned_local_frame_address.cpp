/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local_frame_address.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2, the object a frame address leads to
 * and an address moved along within a frame object: '*&x', '( &s )->m', '( &x )[ 0 ]',
 * a local array plus an integer, a structured binding into a copy the function made --
 * each a pointer to, or a reference to, an object the function's own frame owns. Then
 * the same questions inside a function template, asked of an instantiation whose types
 * are known, and of a generic lambda, asked of each specialization: a by-value 'auto'
 * parameter returned by reference. The compiler warns of most of them, and until
 * 2026-10-22 neither this rule nor Rule 6.8.1 reported any.
 */
#include <cstdint>

namespace corpus
{
    struct Pair
    {
        std::int32_t first  = 0;
        std::int32_t second = 0;
    };

    std::int32_t& reference_through_an_address()
    {
        std::int32_t number = 0;

        return *&number; //@ R342
    }

    std::int32_t& member_through_an_address()
    {
        Pair local;

        return (&local)->second; //@ R342
    }

    std::int32_t* address_of_a_member_through_an_address()
    {
        Pair local;

        return &(&local)->first; //@ R342
    }

    std::int32_t& element_of_an_address()
    {
        std::int32_t number = 0;

        return (&number)[0]; //@ R342
    }

    std::int32_t* array_plus_one()
    {
        std::int32_t numbers[2] = { 0, 1 }; //@ R399

        return numbers + 1; //@ R342
    }

    std::int32_t* one_plus_array()
    {
        std::int32_t numbers[2] = { 0, 1 }; //@ R399

        return 1 + numbers; //@ R342
    }

    std::int32_t& binding_into_a_copy()
    {
        const Pair   source{ 1, 2 };
        auto [first, second] = source;

        return first; //@ R342
    }

    std::int32_t& binding_into_a_copied_array()
    {
        std::int32_t source[2] = { 1, 2 }; //@ R399
        auto [first, second]   = source; //@ R399

        return second; //@ R342
    }

    template <typename T>
    T& one_of_two_template_locals(bool first)
    {
        T one{};
        T two{};

        return first ? one : two; //@ R342
    }

    std::int32_t& instantiated_one_of_two(bool first)
    {
        return one_of_two_template_locals<std::int32_t>(first);
    }

    std::int32_t generic_lambdas_by_value()
    {
        auto by_reference = [](auto value) -> auto& { return value; }; //@ R342
        auto by_address   = [](auto value) -> auto* { return &value; }; //@ R342
        std::int32_t local = 0;

        return by_reference(local) + *by_address(local);
    }
} // namespace corpus
