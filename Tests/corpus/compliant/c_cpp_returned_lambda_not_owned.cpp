/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_returned_lambda_not_owned.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 compliant — MISRA C++:2023 Rule 6.8.2, returned lambdas whose captures reach no
 * object of the returning function's own frame, and throws a function's own try
 * catches. Each lambda here was reported until 2026-10-22:
 *
 *   - a reference captured by reference -- a reference parameter, a reference to const
 *     named by a capture default, a local reference bound to what a pointer addresses
 *     -- refers to the object the reference is bound to, not to the reference;
 *   - an init-capture by reference of what a reference parameter, '*this' or a pointer
 *     parameter designates;
 *   - a lambda returned from a lambda, capturing what the outer one captured: the
 *     enclosing function's object, the outer closure's copy, or the outer closure's
 *     init-capture, none of them the outer lambda's frame;
 *   - a reference member of a local, captured through an init-capture by reference;
 *   - a function template's by-value parameter captured by reference, where the only
 *     instantiation makes the parameter a reference.
 *
 * And a throw of a local's address that the throwing function's own try statement
 * catches -- in a lambda, a local class's member, and the function around them.
 */
#include <cstdint>
#include <vector>

namespace corpus
{
    struct Engine
    {
        std::int32_t level = 0;

        auto reader()
        {
            return [&self = *this]() { return self.level; };
        }
    };

    struct Box
    {
        std::int32_t& target;
    };

    std::int32_t g_shared = 0; //@ R340

    auto captured_reference_parameter(const std::int32_t& given)
    {
        return [&given]() { return given; };
    }

    auto default_capture_of_a_reference(const std::int32_t& given)
    {
        return [&]() { return given + 1; }; //@ R358
    }

    auto local_reference_to_what_a_pointer_addresses(std::int32_t* where)
    {
        std::int32_t& alias = *where;

        return [&alias]() { return alias; };
    }

    auto init_capture_of_a_reference_parameter(std::vector<std::int32_t>& items)
    {
        return [&list = items]() { return list.size(); };
    }

    auto init_capture_of_what_a_pointer_addresses(std::int32_t* where)
    {
        return [&value = *where]() { return value; };
    }

    auto init_capture_of_a_reference_member()
    {
        Box box{ g_shared };

        return [&value = box.target]() { return value; };
    }

    std::int32_t inner_capturing_the_enclosing_functions_object(std::int32_t seed)
    {
        std::int32_t number = seed;
        auto         outer  = [&number]() { return [&number]() { return number + 1; }; };
        auto         inner  = outer();

        return inner();
    }

    std::int32_t
    inner_capturing_the_address_of_the_enclosing_functions_object(std::int32_t seed)
    {
        std::int32_t number = seed;
        auto         outer = [&number]() { return [where = &number]() { return *where + 1; }; };
        auto         inner = outer();

        return inner();
    }

    std::int32_t inner_capturing_by_default(std::int32_t seed)
    {
        std::int32_t number = seed;
        auto         outer  = [&]() { return [&]() { return number + 1; }; }; //@ R358 R358

        return outer()();
    }

    std::int32_t inner_capturing_the_outer_closures_copy(std::int32_t seed)
    {
        auto outer = [seed]() mutable { return [&seed]() { return seed + 1; }; };

        return outer()();
    }

    std::int32_t inner_capturing_the_outer_closures_init_capture()
    {
        auto outer = [count = 1]() mutable { return [&count]() { return count + 1; }; };

        return outer()();
    }

    template <typename T> auto keep_by_reference(T value)
    {
        return [&value]() { return value; };
    }

    std::int32_t only_instantiated_with_a_reference()
    {
        std::int32_t number = 0;

        return keep_by_reference<std::int32_t&>(number)();
    }

    void throw_a_lambda_catches_itself()
    {
        auto run = []()
        {
            try
            {
                std::int32_t number = 0;
                throw &number; //@ R427
            }
            catch (...)
            {
            }
        };

        run();
    }

    void throw_a_local_class_member_catches_itself()
    {
        struct Local
        {
            static void run()
            {
                try
                {
                    std::int32_t number = 0;
                    throw &number; //@ R427
                }
                catch (...)
                {
                }
            }
        };

        Local::run();
    }

    void throw_the_function_catches_beside_a_lambda()
    {
        try
        {
            auto         run    = []() { return 1; };
            std::int32_t number = run();
            throw &number; //@ R427
        }
        catch (...)
        {
        }
    }
} // namespace corpus
