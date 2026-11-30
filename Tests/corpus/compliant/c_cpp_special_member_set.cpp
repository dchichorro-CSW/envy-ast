/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_special_member_set.cpp
* Description: Compliant case for MISRA C++:2023 Rule 15.0.1 (R415).
********************************************************************************
*/

/* R415 (15.0.1) compliant.

   The standard's own compliant examples, and each is a different way of being
   coherent.

   The Rule of Zero: declare none of the special members and let the class's own
   members decide what it can do. An empty tag type and a plain value type are
   both this, and both are the answer the rule's rationale prefers.

   A scoped manager: a destructor that really does something, and a class made
   unmovable by deleting one operation, so nothing can copy or move the resource
   out from under it.

   A polymorphic base: unmovable, with a public virtual destructor, so deleting
   through a pointer to it is correct rather than merely possible.

   And an aggregate base, which the rule excepts by name so that a tag or mix-in
   can still be inherited from for the empty base optimization. */
#include <cstdint>

namespace corpus
{
    // Rule of Zero.
    struct Tag
    {
    };

    struct Value
    {
        std::int32_t held{ 42 };
    };

    // A scoped manager: the destructor does real work, and deleting the move
    // assignment makes the class unmovable so the resource cannot escape.
    class Guard
    {
    public:
        explicit Guard(std::int32_t initial) : held(initial)
        {
        }

        ~Guard()
        {
            held = 0;
        }

        Guard& operator=(Guard&&) = delete;

    private:
        std::int32_t held;
    };

    // A polymorphic base: unmovable, with a public virtual destructor. '= default'
    // is declared but not customized, which is exactly what the rule wants here.
    struct PolyBase
    {
        virtual void act() = 0;

        virtual ~PolyBase() = default;

        PolyBase& operator=(PolyBase&&) = delete;
    };

    struct Derived : PolyBase
    {
        void act() override;
    };

    // A base with a protected destructor cannot be deleted through, so the risk it
    // guards against cannot arise.
    class ProtectedBase
    {
    public:
        void act();

    protected:
        ~ProtectedBase() = default;
    };

    class UsesProtectedBase : public ProtectedBase
    {
    };

    // An aggregate base is excepted by name.
    struct Aggregate
    {
    };

    struct Child : Aggregate
    {
    };
} // namespace corpus
