/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lifetime_assigned_temporary.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) non-compliant: a reference bound to what an assignment to a temporary
// hands back. The assignment returns the temporary itself, and the temporary is destroyed
// at the end of the declaration, so the reference dangles from the moment it exists and
// every access through it reaches an object that is gone. The standard's own shape is the
// first -- the copy assignment the compiler declares -- and the compiler gives no warning
// of it. Then a defaulted operator, one written out that returns '*this', a compound
// assignment that does, a const reference, a member function that hands back its own
// object, and a return of such a reference. Rules 6.8.4 and 15.0.2 report the members
// written out here because a reference qualifier would forbid calling them on a
// temporary at all, which is how the defect is prevented.
#include <cstdint>

namespace corpus
{
    struct Plain
    {
        std::int32_t value = 0;

        void touch()
        {
        }
    };

    struct Defaulted
    {
        std::int32_t value = 0;

        Defaulted& operator=(const Defaulted&) = default;
    };

    struct Written
    {
        std::int32_t value = 0;

        Written& operator=(const Written& other) //@ R344 R415 R416
        {
            value = other.value;

            return *this;
        }
    };

    struct Counter
    {
        std::int32_t value = 0;

        Counter& operator+=(std::int32_t step) //@ R344
        {
            value += step;

            return *this;
        }
    };

    struct Builder
    {
        std::int32_t value = 0;

        Builder& with(std::int32_t given) //@ R344
        {
            value = given;

            return *this;
        }
    };

    void sink(std::int32_t value);

    void implicit_assignment()
    {
        Plain source{};

        auto& bound = (Plain{} = source);
        bound.touch(); //@ R341
    }

    void defaulted_assignment()
    {
        Defaulted source{};

        auto& bound = (Defaulted{} = source);
        sink(bound.value); //@ R341
    }

    void written_assignment()
    {
        Written source{};

        Written& bound = (Written{} = source);
        bound.value    = 1; //@ R341
    }

    void compound_assignment()
    {
        auto& bound = (Counter{} += 2);
        sink(bound.value); //@ R341
    }

    void const_reference()
    {
        Plain source{};

        const Plain& bound = (Plain{} = source);
        sink(bound.value); //@ R341
    }

    void member_handing_back_itself()
    {
        Builder& bound = Builder{}.with(3);
        sink(bound.value); //@ R341
    }

    Plain& returned_from_a_temporary(const Plain& source)
    {
        return (Plain{} = source); //@ R341
    }
} // namespace corpus
