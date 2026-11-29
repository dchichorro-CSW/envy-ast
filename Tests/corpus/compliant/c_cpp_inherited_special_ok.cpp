/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_inherited_special_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 15.1.4 (R420).
********************************************************************************
*/

/*
 * R420 compliant — MISRA C++:2023 Rule 15.1.4 over a using-declaration that names a
 * base's constructors and brings none of them. Every constructor the class has is
 * then one it declares, and each initializes the member:
 *
 *   - a copy or move constructor is never inherited -- overload resolution passes over
 *     an inherited one;
 *   - a base's constructor with no parameters is hidden by the class's own default
 *     constructor, and one with the parameter types of a constructor the class
 *     declares is hidden by that one;
 *   - a deleted constructor constructs nothing, inherited or not.
 *
 * Until 2026-10-17 any constructor of the base counted, and each using-declaration
 * below was reported for leaving the member uninitialized.
 */
#include <cstdint>

namespace corpus
{
class Plain
{
public:
    Plain() {}
    Plain(const Plain&) = default;
};

class FromPlain : public Plain                  //@ R415
{
public:
    using Plain::Plain;
    FromPlain() : Plain{}, value{ 0 } {}
    explicit FromPlain(std::int32_t start) : Plain{}, value{ start } {}

    std::int32_t get() const;

private:
    std::int32_t value;
};

class Sized
{
public:
    explicit Sized(std::int32_t size) : size_{ size } {}
    Sized(const Sized&) = default;
    Sized(Sized&&)      = default;

private:
    std::int32_t size_;
};

class FromSized : public Sized                  //@ R415
{
public:
    using Sized::Sized;
    explicit FromSized(std::int32_t size) : Sized{ size }, used{ 0 } {}

    std::int32_t get() const;

private:
    std::int32_t used;
};

class Refused
{
public:
    Refused() {}
    Refused(std::int32_t first, std::int32_t second) = delete;
};

class FromRefused : public Refused              //@ R415
{
public:
    using Refused::Refused;
    FromRefused() : Refused{}, count{ 0 } {}

    std::int32_t get() const;

private:
    std::int32_t count;
};

std::int32_t use_them()
{
    const FromPlain   plain{ 1 };
    const FromSized   sized{ 2 };
    const FromRefused refused;

    return plain.get() + sized.get() + refused.get();
}
} // namespace corpus
