/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_casts_and_classes.cpp
* Description: Non-compliant C++ case: casts and classes.
********************************************************************************
*/

/*
 * R360 / R363 / R367 / R408 / R423 / R424 / R426 non-compliant — MISRA C++:2023
 * Rules 8.2.2, 8.2.5, 8.2.9, 13.1.1, 16.5.1, 16.5.2 and 17.8.1. A C-style and a
 * functional-notation cast, which convert almost anything to anything without
 * saying why; a reinterpret_cast between unrelated types; typeid applied to a
 * polymorphic expression, which is evaluated at run time and is the one form that
 * can throw; a virtually inherited base; overloads of the logical operators,
 * whose short-circuiting silently disappears, and of address-of, which breaks the
 * identity a reader relies on; and an explicitly specialized function template,
 * which overload resolution frequently declines to choose.
 */
#include <cstdint>
#include <typeinfo>

namespace corpus
{
class Base
{
public:
    virtual ~Base() = default;
    virtual std::int32_t value() const = 0;
};

class Left : virtual public Base                //@ R408
{
public:
    std::int32_t value() const override
    {
        return 1;
    }
};

class Right : virtual public Base               //@ R408
{
public:
    std::int32_t value() const override
    {
        return 2;
    }
};

class Widget
{
public:
    bool operator&&(const Widget& other) const  //@ R423 R425
    {
        return ready && other.ready;
    }

    bool operator||(const Widget& other) const  //@ R423 R425
    {
        return ready || other.ready;
    }

    Widget* operator&()                         //@ R344 R424
    {
        return this;
    }

private:
    bool ready = false;
};

template <typename T>
T scale(T value)
{
    return value + value;
}

template <>
std::int32_t scale<std::int32_t>(std::int32_t value)    //@ R426
{
    return value * 2;
}

std::int32_t truncate(std::int64_t wide)
{
    return (std::int32_t)wide;                  //@ R360
}

std::int32_t rounded(double value)
{
    return std::int32_t(value);                 //@ R360
}

std::int32_t* as_integers(double* values)
{
    return reinterpret_cast<std::int32_t*>(values);     //@ R363
}

const char* name_of(const Base& object)
{
    return typeid(object).name();               //@ R367
}

} // namespace corpus