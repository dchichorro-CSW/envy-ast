/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_assigned_copied.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: what an assignment to a temporary hands back, where nothing
// is left referring to the temporary once it is destroyed. The result is copied into an
// object of its own while the temporary still exists; only its address is taken; the
// operator's body is not in the unit, so what it returns is not known; or the operator
// returns an object that outlives the call -- the compiler warns of that one, and the
// warning is wrong. A member function that hands back another object than its own is
// not this shape either.
#include <cstdint>

namespace corpus
{
    struct Plain
    {
        std::int32_t value = 0;
    };

    struct Declared
    {
        std::int32_t value = 0;

        Declared& operator=(const Declared& other); //@ R415 R416
    };

    struct Elsewhere
    {
        std::int32_t value = 0;

        Elsewhere& operator=(const Elsewhere&) //@ R415 R416
        {
            static Elsewhere kept; //@ R339

            return kept;
        }
    };

    struct Registry
    {
        std::int32_t value = 0;

        static Registry& shared();

        Registry& other()
        {
            return shared();
        }
    };

    void sink(std::int32_t value);

    void keep(const Plain* object);

    void copied_while_it_exists()
    {
        Plain source{};

        Plain copy = (Plain{} = source);
        sink(copy.value);
    }

    void only_its_address()
    {
        Plain source{};

        auto& bound = (Plain{} = source);
        keep(&bound);
    }

    void body_not_in_the_unit()
    {
        Declared source{};

        auto& bound = (Declared{} = source);
        sink(bound.value);
    }

    void returns_an_object_that_outlives_the_call()
    {
        Elsewhere source{};

        auto& bound = (Elsewhere{} = source);
        sink(bound.value);
    }

    void member_handing_back_another_object()
    {
        Registry& bound = Registry{}.other();
        sink(bound.value);
    }
} // namespace corpus
