/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_destroyed_once.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: an object destroyed by name that its scope does not
// destroy again on an object whose lifetime is over. A class whose destructor does
// nothing reads and writes nothing when its scope ends; an object is created in the
// storage again before the scope is left -- by a placement new, or by a call into code
// that may do so; the function never leaves the scope -- it calls a function that does
// not return, or loops for ever; the destruction is in code that never runs; or the
// object's address went somewhere the rule cannot follow.
#include <cstdint>
#include <cstdlib>
#include <new>

namespace corpus
{
    struct Plain
    {
        std::int32_t value = 0;
    };

    struct Counted
    {
        std::int32_t value = 0;

        ~Counted();
    };

    void rebuild();

    void keep(Counted* object);

    void destructor_that_does_nothing()
    {
        Plain local;

        local.~Plain();
    }

    void created_again_by_placement_new()
    {
        Counted local;

        local.~Counted();
        ::new (&local) Counted{}; //@ R457
    }

    void created_again_by_a_call()
    {
        Counted local;

        local.~Counted();
        rebuild();
    }

    void never_leaves_by_returning()
    {
        Counted local;

        local.~Counted();
        std::abort(); //@ R434
    }

    void never_leaves_at_all()
    {
        Counted local;

        local.~Counted();

        while (true)
        {
        }
    }

    void destroyed_only_in_code_that_never_runs()
    {
        Counted local;

        if (false) //@ R301
        {
            local.~Counted(); //@ R300
        }
    }

    void address_handed_on()
    {
        Counted local;

        keep(&local);
        local.~Counted();
    }
} // namespace corpus
