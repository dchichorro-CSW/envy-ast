/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_classes.cpp
* Description: Non-compliant C++ case: classes.
********************************************************************************
*/

/*
 * R329 / R409 / R410 / R411 / R418 / R420 / R421 non-compliant — MISRA C++:2023
 * Rules 6.0.4, 13.1.2, 13.3.1, 13.3.2, 15.1.2, 15.1.4 and 15.1.5. The name main
 * used for something that is not the entry point; a base reached both virtually
 * and non-virtually; overrides that say so nowhere and one that repeats virtual;
 * an override changing a default argument; a constructor leaving its base and its
 * members uninitialized; and a class with an initializer-list constructor and
 * others besides.
 */
#include <cstdint>
#include <initializer_list>

namespace corpus
{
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

protected:
    std::int32_t held = 0;
};

class Shared : public Base
{
};

class ViaVirtual : virtual public Base          //@ R408
{
};

class Mixed : public Shared, public ViaVirtual  //@ R409
{
};

class Silent : public Base
{
public:
    std::int32_t plain() const                  //@ R410
    {
        return 1;
    }

    virtual std::int32_t scaled(std::int32_t factor = 2) const override    //@ R410 R411
    {
        return factor;
    }
};

class Uninitialized : public Base
{
public:
    explicit Uninitialized(std::int32_t value)  //@ R418
    {
        count = value;
    }

private:
    std::int32_t count;                         //@ R420
    std::int32_t spare;                         //@ R420
};

class Braced
{
public:
    // Callable with one argument and not explicit, so 15.1.3 reports it too.
    Braced(std::initializer_list<std::int32_t> values) : size(values.size())    //@ R421 R419
    {
    }

    explicit Braced(std::int32_t value) : size(static_cast<std::size_t>(value))
    {
    }

private:
    std::size_t size;
};

namespace tools
{
    std::int32_t main()                         //@ R329
    {
        return 0;
    }
} // namespace tools

} // namespace corpus