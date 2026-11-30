/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_member_lookup.cpp
* Description: Compliant case for MISRA C++:2023 Rules 6.4.2 and 13.3.4 (R335, R413).
********************************************************************************
*/

/*
 * R335 / R413 compliant — MISRA C++:2023 Rules 6.4.2 and 13.3.4.
 *
 * All four of 6.4.2's exceptions are here, and each is a case where the
 * concealment is either invisible or deliberate: a privately inherited base is
 * not reachable from outside the derived class; an override of a virtual base
 * function is the mechanism working as intended; a using-declaration puts the
 * base overloads in beside the new one, which is exactly the fix the rule asks
 * for; and a copy or move assignment operator is excepted outright, since every
 * class has one.
 *
 * For 13.3.4, three shapes that must stay silent. A comparison with nullptr is
 * the one question about such a pointer that has a defined answer. A constant
 * naming a non-virtual member is known not to be virtual, whatever else the
 * class holds. And a pointer whose type matches nothing virtual in its class
 * cannot be holding a virtual member — the second is the case a detector is most
 * likely to get wrong, because a virtual *destructor* has a matching signature
 * and can never be pointed at.
 */
#include <cstdint>

namespace corpus
{
class Base
{
public:
    void         by_value(std::int32_t value);
    void         overloaded(std::int32_t value);
    void         unrelated(char letter);
    virtual void polymorphic();
    virtual ~Base() = default;
};

class OverridesInstead : public Base
{
public:
    void polymorphic() override;
};

class IntroducesTheBaseOverloads : public Base
{
public:
    using Base::overloaded;
    void overloaded(float value);
};

class InheritsPrivately : private Base
{
public:
    void by_value(float value);
};

class HasItsOwnAssignment : public Base
{
public:
    // Defaulted rather than user-provided: the name still conceals the base's,
    // which is what this fixture is about, and Rule 15.0.1 obliges a customized
    // destructor only where the operations themselves are customized.
    HasItsOwnAssignment& operator=(const HasItsOwnAssignment& other) = default;
    HasItsOwnAssignment& operator=(HasItsOwnAssignment&& other)      = default;
};

class DeclaresSomethingElse : public Base
{
public:
    void nothing_of_that_name(std::int32_t value);
};

class Comparable
{
public:
    void         plain();
    void         other();
    virtual void dispatched(std::int32_t value);
    virtual ~Comparable() = default;
};

bool against_nullptr(void (Comparable::*given)(std::int32_t))
{
    return given != nullptr;
}

bool constants_naming_non_virtuals()
{
    return &Comparable::plain != &Comparable::other;
}

bool nothing_virtual_of_that_type(void (Comparable::*given)())
{
    // Comparable's only virtual function takes an argument, and its destructor
    // cannot be the target of a pointer to member at all — so nothing this
    // pointer could hold is virtual.
    return given == &Comparable::other;
}
} // namespace corpus
