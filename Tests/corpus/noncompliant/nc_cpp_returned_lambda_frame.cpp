/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_lambda_frame.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

//@std c++20
/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2, returned lambdas whose captures reach
 * an object of the returning function's own frame, read off what each capture's
 * initializer designates: an init-capture by reference of a local, of an element of a
 * local array, and of whichever of two locals a conditional chooses; an init-capture by
 * copy holding a local's address through a cast; a structured binding into a copy the
 * function made, captured by reference (C++20); a lambda returned from a lambda
 * capturing the outer lambda's own local and its by-value parameter; and a function
 * template's by-value parameter captured by reference, in the instantiation that keeps
 * it a copy. Until 2026-10-22 the cast and the binding were not reported, and the
 * init-captures were named by the capture rather than by the frame's object.
 */
#include <cstdint>

namespace corpus
{
    struct Pair
    {
        std::int32_t first  = 0;
        std::int32_t second = 0;
    };

    auto init_capture_of_a_local()
    {
        std::int32_t number = 0;

        return [&value = number]() { return value; }; //@ R342
    }

    auto init_capture_of_an_element()
    {
        std::int32_t numbers[2] = { 0, 1 }; //@ R399

        return [&value = numbers[1]]() { return value; }; //@ R342
    }

    auto init_capture_of_one_of_two_locals(bool first)
    {
        std::int32_t one = 1;
        std::int32_t two = 2;

        return [&value = first ? one : two]() { return value; }; //@ R342
    }

    auto init_capture_of_an_address_through_a_cast()
    {
        std::int32_t number = 0;

        return [where = static_cast<const void*>(&number)]() { return where; }; //@ R342
    }

    auto binding_into_a_copy_captured_by_reference()
    {
        const Pair source{ 1, 2 };
        auto [first, second] = source;

        return [&first]() { return first; }; //@ R342
    }

    std::int32_t inner_capturing_the_outer_lambdas_own_local()
    {
        auto outer = []()
        {
            std::int32_t number = 0;

            return [&number]() { return number; }; //@ R342
        };

        return outer()();
    }

    std::int32_t inner_capturing_the_outer_lambdas_parameter()
    {
        auto outer = [](std::int32_t given) { return [&given]() { return given; }; }; //@ R342

        return outer(1)();
    }

    template <typename T> auto keep_by_reference(T value)
    {
        return [&value]() { return value; }; //@ R342
    }

    std::int32_t instantiated_with_a_copy()
    {
        return keep_by_reference<std::int32_t>(1)();
    }
} // namespace corpus
