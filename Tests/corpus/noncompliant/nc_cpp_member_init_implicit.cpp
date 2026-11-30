/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_member_init_implicit.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 15.1.4 (R420).
********************************************************************************
*/

/*
 * R420 non-compliant — MISRA C++:2023 Rule 15.1.4 over the constructors nobody
 * wrote. A class declaring no constructor, and not an aggregate, has an
 * implicit default one, and the constructors a using-declaration inherits from a
 * base initialize the base and leave this class's own members to their default
 * member initializers. Either way a member with no default member initializer whose
 * type runs no constructor is accessible before it holds a value.
 *
 * The finding is where the standard's own example marks it: at the class, for the
 * implicit constructor, and at the using-declaration for the inherited ones. Both
 * went unreported until 2026-10-17. A base's constructor with no parameters is among
 * the inherited ones when the class declares constructors of its own and no default
 * one: nothing hides it, and 'Gathered g;' runs it.
 */
#include <cstdint>
#include <string>

namespace corpus
{
class Building                                  //@ R420 R414
{
public:
    std::int32_t height;

private:
    std::string name;
};

class Gauge                                     //@ R420
{
public:
    virtual ~Gauge() = default;
    virtual std::int32_t read() const;

    std::int32_t level;
};

class Base
{
public:
    explicit Base(std::int32_t start) : first{ start } {}

private:
    std::int32_t first;
};

class Derived : public Base                     //@ R415
{
public:
    Derived() : Base{ 0 }, second{} {}
    using Base::Base;                           //@ R420

private:
    std::int32_t second;
};

template <typename T>
class Wrapped : public Base                     //@ R415
{
public:
    using Base::Base;                           //@ R420

private:
    T held;
};

class Empty
{
public:
    Empty() {}
};

class Gathered : public Empty                   //@ R415
{
public:
    using Empty::Empty;                         //@ R420
    explicit Gathered(std::int32_t start) : Empty{}, total{ start } {}

private:
    std::int32_t total;
};

std::int32_t use_them()
{
    const Wrapped<std::int32_t> wrapped{ 1 };
    const Derived               derived{ 2 };
    const Gathered              gathered{ 3 };

    static_cast<void>(wrapped);
    static_cast<void>(derived);
    static_cast<void>(gathered);

    return 0;
}
} // namespace corpus
