/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_special_member_set.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 15.0.1 (R415).
********************************************************************************
*/

/* R415 (15.0.1): a class whose set of special member functions is not coherent.

   The largest single guideline in the standard, and four requirement groups. A
   class must satisfy every one that applies to it, so it can breach more than one
   at once.

   The hinge of the whole rule is the word *customized*: user-provided and not
   defaulted. '= default' is declared but not customized, which is why the
   compliant answer to most of this is to write '= default', or to write nothing
   at all and let the members look after themselves.

   Three groups are answered from declarations here. The category group — a class
   is unmovable, move-only or copy-enabled and nothing else — is answered only
   where the declarations settle it, because deciding is_copy_constructible_v in
   general needs the trait machinery an AST consumer does not have. */
#include <cstdint>

namespace corpus
{
    // A destructor with a body is how a class says it manages a resource. This one
    // says it and then does nothing — and the nested empty block does not help,
    // which the standard's own example makes a point of.
    struct EmptyDestructor
    {
        ~EmptyDestructor() //@ R415
        {
            {
                ;
            }
        }
    };

    // Writes its own copy constructor, so it is doing something the compiler could
    // not — and leaves the destructor to the compiler anyway.
    class CopiesButDoesNotClean
    {
    public:
        CopiesButDoesNotClean() = default;

        CopiesButDoesNotClean(const CopiesButDoesNotClean& other) //@ R415
            : value(other.value)
        {
        }

    private:
        std::int32_t value = 0;
    };

    // Copy-constructible but not move-constructible: no category allows that, and a
    // copyable type is always movable.
    class NonMovable //@ R415
    {
    public:
        NonMovable() = default;

        NonMovable(const NonMovable& other);

        NonMovable(NonMovable&&) = delete;

        ~NonMovable();
    };

    // A public base that is not an aggregate and whose destructor is public and
    // non-virtual: deleting a derived object through it skips the derived destructor.
    struct PolyBaseWrong
    {
        virtual void act();
    };

    struct DerivedWrong : PolyBaseWrong //@ R415
    {
    };
} // namespace corpus
