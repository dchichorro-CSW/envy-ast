/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_member_init_defaulted.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 15.1.4 (R420).
********************************************************************************
*/

/*
 * R420 non-compliant — MISRA C++:2023 Rule 15.1.4 over a default constructor
 * defaulted where it is declared. The amplification treats such a constructor as if
 * the body it synthesizes had been written, and that body names no member: a member
 * with no default member initializer whose type runs no constructor is left without
 * a value -- an integer, an array of them, a std::array of them, and a member whose
 * type a template argument supplies.
 *
 * Until 2026-10-17 only a constructor somebody wrote was asked, so '= default'
 * inside the class went unreported while the same constructor defined outside it,
 * which is user-provided, was a finding.
 */
#include <array>
#include <cstdint>
#include <string>

namespace corpus
{
class Person
{
public:
    Person() = default;                         //@ R420

private:
    std::string  name;
    std::int32_t age;
    std::int32_t income = 1000;
};

struct Samples
{
    Samples() = default;                        //@ R420 R420

    std::int32_t                readings[4];
    std::array<std::int32_t, 4> spares;
    std::int32_t                count = 0;
};

template <typename T>
struct Slot
{
    Slot() = default;                           //@ R420

    T            value;
    std::int32_t uses = 0;
};

std::int32_t use_them()
{
    // Under C++17 a class whose only constructor is defaulted where it is declared
    // is still an aggregate, so the two objects of one are asked where they are
    // created as well (nc_cpp_aggregate_uninitialised.cpp).
    Person                 person;
    Samples                samples;             //@ R420
    Slot<std::int32_t>     number;              //@ R420
    Slot<std::string>      text;

    static_cast<void>(person);
    static_cast<void>(text);

    return samples.count + number.uses;
}
} // namespace corpus
