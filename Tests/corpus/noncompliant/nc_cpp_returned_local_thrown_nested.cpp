/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local_thrown_nested.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2, a throw of a local's address that
 * leaves the function throwing it, where that function is written inside a try block of
 * another: a lambda's body, a local class's member, a lambda inside a lambda, and a
 * generic lambda's specialization. A try statement around a function's definition
 * catches nothing the function throws when it is called -- the function's own try
 * statements are what the amplification counts -- and until 2026-10-22 only the generic
 * lambda was reported. Rule 18.1.1 is not asked of a generic lambda's specialization,
 * so its throw carries no R427.
 */
#include <cstdint>

namespace corpus
{
    void lambda_written_in_a_try_block()
    {
        try
        {
            auto run = []()
            {
                std::int32_t number = 0;
                throw &number; //@ R342 R427
            };

            run();
        }
        catch (...)
        {
        }
    }

    void local_class_written_in_a_try_block()
    {
        try
        {
            struct Local
            {
                static void run()
                {
                    std::int32_t number = 0;
                    throw &number; //@ R342 R427
                }
            };

            Local::run();
        }
        catch (...)
        {
        }
    }

    void lambda_inside_a_lambda_in_a_try_block()
    {
        try
        {
            auto outer = []()
            {
                auto inner = []()
                {
                    std::int32_t number = 0;
                    throw &number; //@ R342 R427
                };

                inner();
            };

            outer();
        }
        catch (...)
        {
        }
    }

    void generic_lambda_written_in_a_try_block()
    {
        try
        {
            auto run = [](auto seed)
            {
                auto number = seed;
                throw &number; //@ R342
            };

            run(1);
        }
        catch (...)
        {
        }
    }
} // namespace corpus
