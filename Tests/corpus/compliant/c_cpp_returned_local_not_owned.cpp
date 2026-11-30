/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_returned_local_not_owned.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 compliant — MISRA C++:2023 Rule 6.8.2, returns that name a local and hand back
 * storage the returning function's frame does not own. Each was reported until
 * 2026-10-22:
 *
 *   - a lambda returning a variable it captures by reference: the object is the
 *     enclosing function's, alive while the lambda runs;
 *   - a lambda returning its copy of a captured variable, or an init-capture: the
 *     object is a member of the closure, not of the call's frame;
 *   - a reference member of a local, which designates what it was bound to, and a
 *     static data member named through a local, which is no part of it;
 *   - a function template instantiated only with a reference type, whose 'T value'
 *     parameter is then a reference; and a generic lambda given a reference type the
 *     same way -- the instantiation is asked, never the pattern;
 *   - a structured binding by reference into the caller's object.
 */
#include <cstdint>

namespace corpus
{
    struct Holder
    {
        std::int32_t& target;
    };

    struct Counted
    {
        static std::int32_t total; //@ R340
        std::int32_t        own = 0;
    };

    struct Pair
    {
        std::int32_t first  = 0;
        std::int32_t second = 0;
    };

    std::int32_t lambda_returning_a_variable_captured_by_reference()
    {
        std::int32_t number = 0;
        auto         get    = [&number]() -> std::int32_t& { return number; };

        get() = 1;

        return number;
    }

    std::int32_t lambda_returning_the_address_of_a_captured_variable()
    {
        std::int32_t number = 0;
        auto         get    = [&number]() -> std::int32_t* { return &number; };

        *get() = 1;

        return number;
    }

    std::int32_t lambda_returning_its_own_copy()
    {
        const std::int32_t number = 0;
        auto               get    = [number]() -> const std::int32_t& { return number; };

        return get();
    }

    std::int32_t lambda_returning_its_init_capture()
    {
        auto get = [kept = 4]() -> const std::int32_t* { return &kept; };

        return *get();
    }

    std::int32_t& reference_member_of_a_local(std::int32_t& given)
    {
        const Holder holder{ given };

        return holder.target;
    }

    std::int32_t* static_member_through_a_local()
    {
        const Counted local{};

        return &local.total;
    }

    template <typename T>
    T& handed_back(T value)
    {
        return value;
    }

    std::int32_t& instantiated_with_a_reference(std::int32_t& given)
    {
        return handed_back<std::int32_t&>(given);
    }

    std::int32_t& generic_lambda_given_a_reference_type(std::int32_t& given)
    {
        auto handed = [](auto value) -> auto& { return value; };

        return handed.template operator()<std::int32_t&>(given);
    }

    std::int32_t& binding_into_the_callers_object(Pair& given)
    {
        auto& [first, second] = given;

        return second;
    }
} // namespace corpus
