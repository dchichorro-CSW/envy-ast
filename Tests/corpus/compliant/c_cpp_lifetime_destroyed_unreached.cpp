/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_destroyed_unreached.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: an object destroyed by name whose scope is never left
// while it is over, read past three ways Clang's graph says a scope is left that the
// program cannot take, or past code the rule cannot follow. Each was reported until
// 2026-10-22:
//
//   - an exception only a handler can stop: the graph lets every exception past a try
//     statement with no handler for everything, and here a handler on the way out
//     catches each one thrown -- of the same type, by reference, by a base class, a
//     pointer converted to void or to a base, a null pointer, in a nested try statement
//     -- and an exception whose type is not known, a rethrow, is taken to be caught;
//   - a throw in the operand of noexcept, which nothing evaluates and the graph builds
//     as a throw all the same;
//   - code the project supplies, run by the library: std::invoke, a std::function
//     called, an algorithm handed a lambda -- any of which may create an object in the
//     storage again, as a call into the project's code may.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <stdexcept>

namespace corpus
{
    struct Counted
    {
        std::int32_t value = 0;

        ~Counted();
    };

    struct Base
    {
        std::int32_t value = 0;
    };

    struct Derived : Base
    {
    };

    std::int32_t g_value   = 0;  //@ R340
    Derived      g_derived = {}; //@ R340

    void rebuild();

    void caught_by_the_same_type(bool fail)
    {
        Counted local;

        local.~Counted();

        try
        {
            if (fail)
            {
                throw 1;
            }

            std::abort(); //@ R434
        }
        catch (std::int32_t)
        {
            std::abort(); //@ R434
        }
    }

    void caught_by_reference_to_const(bool fail)
    {
        Counted local;

        local.~Counted();

        try
        {
            if (fail)
            {
                throw 1;
            }

            std::abort(); //@ R434
        }
        catch (const std::int32_t&)
        {
            std::abort(); //@ R434
        }
    }

    void caught_by_a_base_class(bool fail)
    {
        Counted local;

        local.~Counted();

        try
        {
            if (fail)
            {
                throw std::runtime_error("failed");
            }

            std::abort(); //@ R434
        }
        catch (const std::exception&)
        {
            std::abort(); //@ R434
        }
    }

    void caught_as_a_pointer_to_void(bool fail)
    {
        Counted local;

        local.~Counted();

        try
        {
            if (fail)
            {
                throw &g_value; //@ R427
            }

            std::abort(); //@ R434
        }
        catch (const void*)
        {
            std::abort(); //@ R434
        }
    }

    void caught_as_a_pointer_to_a_base(bool fail)
    {
        Counted local;

        local.~Counted();

        try
        {
            if (fail)
            {
                throw &g_derived; //@ R427
            }

            std::abort(); //@ R434
        }
        catch (Base*)
        {
            std::abort(); //@ R434
        }
    }

    void a_null_pointer_caught_as_a_pointer(bool fail)
    {
        Counted local;

        local.~Counted();

        try
        {
            if (fail)
            {
                throw nullptr;
            }

            std::abort(); //@ R434
        }
        catch (std::int32_t*)
        {
            std::abort(); //@ R434
        }
    }

    void caught_in_a_nested_try(bool fail)
    {
        Counted local;

        local.~Counted();

        try
        {
            try
            {
                if (fail)
                {
                    throw 1;
                }

                std::abort(); //@ R434
            }
            catch (double)
            {
                std::abort(); //@ R434
            }
        }
        catch (std::int32_t)
        {
            std::abort(); //@ R434
        }
    }

    void a_rethrow_whose_type_is_not_known(bool fail)
    {
        Counted local;

        local.~Counted();

        try
        {
            if (fail)
            {
                throw; //@ R428
            }

            std::abort(); //@ R434
        }
        catch (std::int32_t)
        {
            std::abort(); //@ R434
        }
    }

    void a_throw_nothing_evaluates()
    {
        Counted local;

        local.~Counted();

        const bool quiet = noexcept(throw 1);

        if (quiet) //@ R301
        {
            std::abort(); //@ R434
        }

        std::abort(); //@ R434
    }

    void rebuilt_through_invoke()
    {
        Counted local;

        local.~Counted();
        std::invoke(rebuild);
    }

    void rebuilt_through_a_function_object(const std::function<void()>& later)
    {
        Counted local;

        local.~Counted();
        later();
    }

    void rebuilt_through_an_algorithm(const std::array<std::int32_t, 2>& values)
    {
        Counted local;

        local.~Counted();
        static_cast<void>(
            std::for_each(values.begin(), values.end(), [](std::int32_t) { rebuild(); }));
    }
} // namespace corpus
