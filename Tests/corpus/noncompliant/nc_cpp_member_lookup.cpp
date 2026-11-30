/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_member_lookup.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 6.4.2 and 13.3.4 (R335, R413).
********************************************************************************
*/

/*
 * R335 / R413 non-compliant — MISRA C++:2023 Rules 6.4.2 and 13.3.4. Two rules
 * about members that are not what they appear to be.
 *
 * 6.4.2: member name lookup stops at the first class that has the name. If the
 * derived class declares anything at all called f, no base is searched — however
 * much better a base overload would have matched — and the call that results is a
 * legal call to the wrong function.
 *
 * 13.3.4: a pointer to a virtual member is a vtable index and an adjustment
 * rather than an address, so comparing one with anything but nullptr has an
 * unspecified result.
 */
#include <cstdint>

namespace corpus
{
class Base // its implicit default constructor leaves 'data' unset //@ R420
{
public:
    void          by_value(std::int32_t value);
    void          overloaded(std::int32_t value);
    void          overloaded(char letter);
    std::int32_t  data;
    virtual void  polymorphic();
    virtual ~Base() = default;
};

class ConcealsAFunction : public Base
{
public:
    // Declaring any 'by_value' at all stops lookup here, so Base::by_value is
    // unreachable through this class — a call with an int32_t converts to float
    // and comes here instead.
    void by_value(float value);                     //@ R335
};

class ConcealsAnOverloadSet : public Base
{
public:
    // One finding, not two: the rule is stated on the *name*, and an overload
    // set is concealed as a set — one using-declaration brings all of it back.
    void overloaded(float value);                   //@ R335
};

class ConcealsWithAVariable : public Base // and this one leaves 'polymorphic' //@ R420
{
public:
    // A variable conceals a base function just as another function does.
    std::int32_t polymorphic;                       //@ R335
};

class Comparable
{
public:
    void         plain();
    void         other();
    virtual void dispatched();
    virtual ~Comparable() = default;
};

bool constant_naming_a_virtual()
{
    return &Comparable::dispatched == &Comparable::other;   //@ R413
}

bool an_unknown_pointer(void (Comparable::*given)())
{
    // Not a compile-time constant, and Comparable has a virtual member of exactly
    // this type — so this pointer might be holding it.
    return given == &Comparable::other;                     //@ R413
}

bool two_unknown_pointers(void (Comparable::*first)(), void (Comparable::*second)())
{
    return first != second;                                 //@ R413
}
} // namespace corpus
