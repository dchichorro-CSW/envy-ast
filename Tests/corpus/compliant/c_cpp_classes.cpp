/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_classes.cpp
* Description: Compliant C++ case: classes.
********************************************************************************
*/

/*
 * Compliant for the inheritance and construction rules, and a guard for each
 * exception they carry:
 *
 *  - An override says so with override; a function that overrides nothing carries
 *    virtual or no specifier at all, and neither is reported.
 *  - An override that repeats the base's default argument, as a constant of the
 *    same value, agrees with it — Rule 13.3.2 asks for agreement, not silence.
 *  - A delegating constructor satisfies Rules 15.1.2 and 15.1.4 through the
 *    constructor it delegates to; a member with a default member initializer, and
 *    one whose own type has a constructor, are both already initialized.
 *  - An empty base has nothing to initialize, so leaving it out of the member
 *    initializer list is not a finding.
 *  - A class whose only constructor is the initializer-list one satisfies Rule
 *    15.1.5; made explicit, it satisfies 15.1.3 as well.
 *  - main is the entry point, and nothing else is called main.
 */
#include <cstdint>
#include <initializer_list>

namespace corpus
{
class Empty
{
};

class Member
{
public:
    Member() : value(0)
    {
    }

    std::int32_t value;
};

class Base
{
public:
    virtual ~Base() = default;

    virtual std::int32_t scaled(std::int32_t factor = 1) const
    {
        return factor;
    }

    virtual std::int32_t plain() const
    {
        return 0;
    }
};

class Derived : public Base, public Empty
{
public:
    explicit Derived(std::int32_t initial) : Base(), count(initial)
    {
    }

    Derived() : Derived(0)
    {
    }

    std::int32_t plain() const override
    {
        return 1;
    }

    std::int32_t scaled(std::int32_t factor = 1) const override
    {
        return factor + count;
    }

    virtual std::int32_t extended() const
    {
        return count;
    }

private:
    std::int32_t count;
    std::int32_t spare = 0;
    Member       member;
};

class Braced
{
public:
    explicit Braced(std::initializer_list<std::int32_t> values) : size(values.size())
    {
    }

private:
    std::size_t size;
};

} // namespace corpus
// A function-try-block, because Rule 18.3.1 asks main for a handler that catches
// everything: an exception escaping it ends the program in an implementation-
// defined way, and whether destructors run first is then the toolchain's choice.
int main()
try
{
    const Derived derived{ 1 };
    const Braced  braced{ { 1, 2, 3 } };

    static_cast<void>(braced);
    return derived.plain();
}
catch (...)
{
    return 1;
}
