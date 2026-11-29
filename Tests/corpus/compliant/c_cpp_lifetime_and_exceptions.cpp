/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_and_exceptions.cpp
* Description: Compliant case for MISRA C++:2023 Rules 15.1.1 and 18.5.1 (R417, R433).
********************************************************************************
*/

/* R417 (15.1.1) and R433 (18.5.1) compliant.

   The dynamic type is never consulted while an object is half-built: the
   constructor calls what it needs by qualified name, so dispatch is static and
   the answer is the one written down; and typeid is applied to a type rather than
   to an object, which asks nothing about any object at all.

   And nothing throws out of a noexcept function: what may throw is either caught
   where it is raised, or raised in a function that does not promise otherwise. */
#include <cstdint>
#include <stdexcept>
#include <typeinfo>

namespace corpus
{
    class Polymorphic
    {
    public:
        Polymorphic();

        virtual ~Polymorphic();

        virtual void ordinary();

    private:
        std::int32_t value;
    };

    Polymorphic::Polymorphic() : value(0)
    {
        // Qualified, so the function called is the one named and no dynamic type
        // is consulted.
        Polymorphic::ordinary();

        // A type operand asks about the type, not about this object.
        static_cast<void>(typeid(Polymorphic));
    }

    Polymorphic::~Polymorphic()
    {
        Polymorphic::ordinary();
    }

    // Whatever is raised is caught where it is raised, so nothing leaves.
    void handles_its_own(std::int32_t value) noexcept
    {
        try
        {
            if (value < 0)
            {
                throw std::runtime_error("negative");
            }
        }
        catch (const std::exception&)
        {
        }
    }

    // Not noexcept, so the rule has nothing to say: the caller is told this may
    // throw and can arrange to catch it.
    void raises(std::int32_t value)
    {
        if (value < 0)
        {
            throw std::runtime_error("negative");
        }
    }
} // namespace corpus
