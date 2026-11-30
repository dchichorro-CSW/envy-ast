/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local_select.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2, a value that may be any of several of
 * the function's own automatic objects: a conditional both of whose arms are such an
 * object, however deep the conditionals nest, and the right operand of a comma, which is
 * what a comma expression hands on. Whichever is chosen is destroyed as the function
 * returns, so no execution of these returns leaves the caller anything to reach. Until
 * 2026-10-22 none of these was reported.
 */
#include <cstdint>

namespace corpus
{
    struct Pair
    {
        std::int32_t first  = 0;
        std::int32_t second = 0;
    };

    void touch();

    std::int32_t& one_of_two_locals(bool first)
    {
        std::int32_t one = 1;
        std::int32_t two = 2;

        return first ? one : two; //@ R342
    }

    std::int32_t* address_of_one_of_two_locals(bool first)
    {
        std::int32_t one = 1;
        std::int32_t two = 2;

        return first ? &one : &two; //@ R342
    }

    std::int32_t* one_of_three(bool first, bool second)
    {
        std::int32_t one   = 1;
        std::int32_t two   = 2;
        std::int32_t three = 3;

        return first ? &one : (second ? &two : &three); //@ R342
    }

    std::int32_t& a_local_or_a_parameter(bool first, std::int32_t given)
    {
        std::int32_t one = 1;

        return first ? one : given; //@ R342
    }

    std::int32_t& members_of_two_locals(bool first)
    {
        Pair left;
        Pair right;

        return first ? left.first : right.second; //@ R342
    }

    std::int32_t& the_same_local_either_way(bool first)
    {
        std::int32_t one = 1;

        return first ? one : one; //@ R342
    }

    void address_of_one_of_two_thrown(bool first)
    {
        std::int32_t one = 1;
        std::int32_t two = 2;

        throw first ? &one : &two; //@ R342 R427
    }

    std::int32_t* address_after_a_comma()
    {
        std::int32_t number = 0;

        return (touch(), &number); //@ R342 R378
    }

    std::int32_t& member_after_a_comma()
    {
        Pair local;

        return (touch(), local.second); //@ R342 R378
    }
} // namespace corpus
