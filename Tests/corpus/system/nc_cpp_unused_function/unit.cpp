/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case nc_cpp_unused_function.
********************************************************************************
*/

/* R307 (0.2.4): a function nothing can reach from outside, that nothing reaches
   from inside either.

   The standard names four shapes of limited visibility — declared in an unnamed
   namespace, a member of a class in one, static at namespace scope, and a
   private non-virtual member — and four ways of being used: called, address
   taken, named in an unevaluated operand, or another function of the same
   overload set used.

   Three things are outside the rule and the last of them is an explicit
   exception: special member functions, functions defined as deleted, and
   anything one declaration marks [[maybe_unused]]. */
#include <cstdint>

namespace corpus
{
    struct Probe
    {
        Probe() = default;  // a special member — outside the rule
        ~Probe() = default; // likewise, and never called here

        std::int32_t published() const // public — visibility is not limited
        {
            return called_privately();
        }

    private:
        std::int32_t called_privately() const // compliant — called above
        {
            return 1;
        }

        std::int32_t never_called() const //@ R307
        {
            return 2;
        }

        virtual void polymorphic() // virtual — a base reference may call it
        {
        }
    };

    static std::int32_t unreachable_static() //@ R307 R338
    {
        return 3;
    }

    namespace
    {
        void unreachable_in_unnamed_namespace() //@ R307
        {
        }

        std::int32_t address_is_taken() // compliant — its address is taken below
        {
            return 4;
        }

        [[maybe_unused]] void excused() // the rule's own exception
        {
        }
    } // namespace

    using Handler = std::int32_t (*)();

    static std::int32_t reachable_static() //@ R338   compliant for 0.2.4 — called
    {
        return 5;
    }

    std::int32_t drive(const Probe& probe) //@ R337
    {
        const Handler handler = &address_is_taken;

        return probe.published() + handler() + reachable_static();
    }
} // namespace corpus
