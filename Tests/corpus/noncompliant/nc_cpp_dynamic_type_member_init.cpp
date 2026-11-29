/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_dynamic_type_member_init.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 15.1.1 (R417).
********************************************************************************
*/

/*
 * R417 non-compliant — MISRA C++:2023 Rule 15.1.1 over a default member initializer
 * that makes a virtual call, in a class where some constructor runs it:
 *
 *   - a copy constructor somebody wrote that does not name the member runs the
 *     initializer, as any written constructor does -- only a defaulted one copies;
 *   - a constructor template whose initializer list does not name the member stands
 *     for constructors that each run it;
 *   - one of the class's constructors does not name the member, though the others
 *     do and the copy constructor is defaulted.
 *
 * The amplification makes a default member initializer part of each constructor that
 * runs it, and the finding is at the call.
 */
#include <cstdint>

namespace corpus
{
class WrittenCopy
{
public:
    explicit WrittenCopy(std::int32_t start) : level{ start } {}
    WrittenCopy(WrittenCopy const& other) : count{ other.count } {}
    virtual ~WrittenCopy();
    virtual std::int32_t compute() const;

private:
    std::int32_t level = compute();             //@ R417
    std::int32_t count = 0;
};

class Templated
{
public:
    template <typename U>
    explicit Templated(U given) : count{ static_cast<std::int32_t>(given) }
    {
    }
    virtual ~Templated();
    virtual std::int32_t compute() const;

private:
    std::int32_t level = compute();             //@ R417
    std::int32_t count;
};

class Mixed
{
public:
    explicit Mixed(std::int32_t start) : level{ start } {}
    Mixed() {}
    Mixed(Mixed const& other) = default;
    virtual ~Mixed();
    virtual std::int32_t compute() const;

private:
    std::int32_t level = compute();             //@ R417
};

std::int32_t use_them()
{
    const WrittenCopy written{ 1 };
    const WrittenCopy copied{ written };
    const Templated   templated{ 2 };
    const Mixed       mixed;

    static_cast<void>(copied);
    static_cast<void>(templated);
    static_cast<void>(mixed);

    return 0;
}
} // namespace corpus
