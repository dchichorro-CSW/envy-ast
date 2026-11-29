/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lifetime_destroyed_again.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) non-compliant: an object of automatic storage duration whose destructor
// is called by name -- 'a.~X ()', std::destroy_at of its address -- and which its scope
// then destroys again, with no object of its type created in its storage in between. The
// second destructor runs on an object whose lifetime is over, which is an access wherever
// that destructor does something. Reported at the call, the second destruction having no
// expression of its own: left at the closing brace, by a return, a break, a continue, a
// goto, a throw out of the function and a throw out of a try block; a parameter at the end
// of the call; a class whose own members make its destructor do something; a lambda's
// local; and the one path of two that creates nothing. An access after the end is reported
// beside it, as it always was. Left as well by an exception no handler on its way out
// catches -- one of a type no handler names, which no arithmetic conversion makes a match,
// one of a class no handler's class is a base of, one passing a nested try statement --
// and past a callable that is made but never called.
#include <cstdint>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>

namespace corpus
{
    struct Counted
    {
        std::int32_t value = 0;

        ~Counted();
    };

    struct Named
    {
        std::string text;
    };

    void rebuild();

    void left_at_the_closing_brace()
    {
        Counted local;

        local.~Counted(); //@ R341
    }

    std::int32_t left_by_a_return()
    {
        Counted local;

        local.~Counted(); //@ R341

        return 1;
    }

    void left_by_a_break(bool again)
    {
        while (again)
        {
            Counted local;

            local.~Counted(); //@ R341
            break;
        }
    }

    void left_by_a_continue(bool again)
    {
        while (again)
        {
            Counted local;

            local.~Counted(); //@ R341
            continue;
        }
    }

    void left_by_a_goto(bool leave)
    {
        {
            Counted local;

            local.~Counted(); //@ R341

            if (leave)
            {
                goto done; //@ R386
            }
        }

    done:
        return;
    }

    void left_by_a_throw()
    {
        Counted local;

        local.~Counted(); //@ R341

        throw 1;
    }

    void left_by_a_throw_out_of_its_try_block()
    {
        try
        {
            Counted local;

            local.~Counted(); //@ R341

            throw 2;
        }
        catch (std::int32_t)
        {
        }
    }

    void a_parameter_destroyed_by_name(Counted given)
    {
        given.~Counted(); //@ R341
    }

    void destroyed_at_its_address()
    {
        Counted local;

        std::destroy_at(&local); //@ R341 R457
    }

    void destroyed_at_its_addressof()
    {
        Counted local;

        std::destroy_at(std::addressof(local)); //@ R341 R457
    }

    void members_with_destructors()
    {
        Named local;

        local.~Named(); //@ R341
    }

    void created_again_on_one_path_only(bool renew)
    {
        Counted local;

        local.~Counted(); //@ R341

        if (renew)
        {
            rebuild();
        }
    }

    void destroyed_in_a_lambda()
    {
        auto run = []()
        {
            Counted local;

            local.~Counted(); //@ R341
        };

        run();
    }

    void destroyed_then_reached()
    {
        Counted local;

        std::destroy_at(&local); //@ R341 R457
        local.value = 1;         //@ R341
    }

    void destroyed_in_a_loop_then_left(bool again)
    {
        Counted local;

        while (again)
        {
            local.~Counted(); //@ R341
            again = false;
        }
    }

    void left_by_an_exception_of_a_type_no_handler_names(bool fail)
    {
        Counted local;

        local.~Counted(); //@ R341

        try
        {
            if (fail)
            {
                throw 1;
            }

            while (true)
            {
            }
        }
        catch (std::int64_t)
        {
            while (true)
            {
            }
        }
    }

    void left_by_an_exception_of_a_class_no_handler_takes(bool fail)
    {
        Counted local;

        local.~Counted(); //@ R341

        try
        {
            if (fail)
            {
                throw std::runtime_error("failed");
            }

            while (true)
            {
            }
        }
        catch (const std::logic_error&)
        {
            while (true)
            {
            }
        }
    }

    void left_by_an_exception_passing_a_nested_try(bool fail)
    {
        Counted local;

        local.~Counted(); //@ R341

        try
        {
            try
            {
                if (fail)
                {
                    throw 1;
                }

                while (true)
                {
                }
            }
            catch (double)
            {
                while (true)
                {
                }
            }
        }
        catch (std::int64_t)
        {
            while (true)
            {
            }
        }
    }

    void left_past_a_callable_never_called()
    {
        Counted local;

        local.~Counted(); //@ R341

        const std::function<void()> later = rebuild;
        static_cast<void>(later);
    }
} // namespace corpus
