/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_lifetime_dynamic_type.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 15.1.1 (R417).
********************************************************************************
*/

/* R417 (15.1.1): an object's dynamic type, used from inside its own constructor
   or destructor.

   While a constructor runs the object is of the class being constructed and not
   of whatever derives from it; while a destructor runs it has already stopped
   being the derived thing. So a virtual call, a typeid or a dynamic_cast answers
   about the class in hand rather than the one the code appears to mean — and a
   virtual call that reaches a *pure* virtual function is undefined outright.

   Undecidable, and the undecidable half is indirection: a pointer that aliases
   'this', and code of another class. What is decided is the direct use, which is
   what the standard's own example is mostly made of, and since 2026-10-17 a call
   on 'this' to a member of the class that makes such a use every time it runs --
   indirect() below, which is the standard's own bar(). */
#include <cstdint>
#include <typeinfo>

namespace corpus
{
    class Polymorphic
    {
    public:
        Polymorphic();

        virtual ~Polymorphic();

        virtual void ordinary();

        virtual void pure() = 0;

        void indirect()
        {
            ordinary();
        }

    private:
        std::int32_t value;
    };

    Polymorphic::Polymorphic() : value(0)
    {
        static_cast<void>(typeid(*this)); //@ R417 R367

        static_cast<void>(typeid(Polymorphic)); // compliant — a type, not the object

        Polymorphic::ordinary(); // compliant — qualified, so dispatched statically

        ordinary(); //@ R417

        pure(); //@ R417

        static_cast<void>(dynamic_cast<Polymorphic*>(this)); //@ R417

        indirect(); //@ R417 -- a member this class defines, making a virtual call every time
    }

    Polymorphic::~Polymorphic()
    {
        ordinary(); //@ R417

        static_cast<void>(typeid(*this)); //@ R417 R367
    }

    // A non-polymorphic class consults no dynamic type, so typeid on it is a
    // compile-time answer and the rule does not apply.
    class Plain
    {
    public:
        Plain()
        {
            static_cast<void>(typeid(*this));
        }

    private:
        std::int32_t value = 0;
    };

    void use()
    {
        const Plain held;

        static_cast<void>(held);
    }
} // namespace corpus
