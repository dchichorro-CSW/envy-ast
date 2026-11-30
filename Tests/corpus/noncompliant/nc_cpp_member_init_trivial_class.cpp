/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_member_init_trivial_class.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 15.1.4 (R420).
********************************************************************************
*/

/*
 * R420 non-compliant — MISRA C++:2023 Rule 15.1.4 over a member of a class type whose
 * default constructor is trivial and which does hold a value: a scalar of its own, one
 * in a member beside an empty one, or one in a base. Default-initializing it leaves
 * that scalar indeterminate, so it is reported from every constructor that does not
 * name the member -- written, defaulted or implicit -- and on an aggregate created with
 * no initializer. Only a class with nothing to initialize at all is let off, which
 * c_cpp_member_init_empty_ok.cpp pins.
 */
#include <cstdint>

namespace corpus
{
struct Tag
{
};

struct Reading
{
    Tag          tag;
    std::int32_t value;
};

struct Counted : Tag
{
    std::int32_t count;
};

struct Derived : Reading
{
};

class Written
{
public:
    explicit Written(std::int32_t start) : start_{ start } {}

    std::int32_t get() const;

private:
    Reading      reading;                       //@ R420
    std::int32_t start_;
};

class Defaulted
{
public:
    Defaulted() = default;                      //@ R420

    std::int32_t get() const;

private:
    Counted counted;
};

class Implicit                                  //@ R420
{
public:
    std::int32_t get() const;

private:
    Derived derived[2];
};

struct Record
{
    Tag     tag;
    Reading reading;
};

std::int32_t use_them()
{
    const Written written{ 1 };
    Defaulted     defaulted;
    Implicit      implicit;
    Record        record;                       //@ R420

    static_cast<void>(record);

    return written.get() + defaulted.get() + implicit.get();
}
} // namespace corpus
