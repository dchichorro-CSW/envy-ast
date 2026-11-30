/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_dynamic_type_member_init_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 15.1.1 (R417).
********************************************************************************
*/

/*
 * R417 compliant — MISRA C++:2023 Rule 15.1.1 over a default member initializer that
 * would make a virtual call, in a class where no constructor runs it:
 *
 *   - a copy or move constructor defaulted where it is declared, or outside the class,
 *     copies or moves the member from its source, and the class's other constructors
 *     each name the member;
 *   - the only constructor is a template, and its initializer list names the member,
 *     so every constructor made from it does;
 *   - a delegating constructor leaves the member to the constructor it delegates to,
 *     which names it.
 *
 * Until 2026-10-17 a defaulted copy or move constructor counted as a constructor that
 * runs the initializer, and a constructor template was not seen at all, so the class
 * read as having only the implicit default constructor.
 */
#include <cstdint>

namespace corpus
{
class Copied
{
public:
    explicit Copied(std::int32_t start) : level{ start } {}
    Copied(Copied const& other) = default;
    Copied(Copied&& other)      = default;
    virtual ~Copied();
    virtual std::int32_t compute() const;

private:
    std::int32_t level = compute();
};

class MovedOutside
{
public:
    MovedOutside() : level{ 0 } {}
    MovedOutside(MovedOutside const& other);
    MovedOutside(MovedOutside&& other) noexcept;
    virtual ~MovedOutside();
    virtual std::int32_t compute() const;

private:
    std::int32_t level = compute();
};

MovedOutside::MovedOutside(MovedOutside const& other)     = default;
MovedOutside::MovedOutside(MovedOutside&& other) noexcept = default;

class Templated
{
public:
    template <typename U>
    explicit Templated(U given) : level{ static_cast<std::int32_t>(given) }
    {
    }
    virtual ~Templated();
    virtual std::int32_t compute() const;

private:
    std::int32_t level = compute();
};

class Delegating
{
public:
    explicit Delegating(std::int32_t start) : level{ start } {}
    Delegating() : Delegating{ 0 } {}
    virtual ~Delegating();
    virtual std::int32_t compute() const;

private:
    std::int32_t level = compute();
};

std::int32_t use_them()
{
    const Copied       copied{ 1 };
    const Copied       again{ copied };
    const MovedOutside moved;
    const MovedOutside copy{ moved };
    const Templated    templated{ 2 };
    const Delegating   delegating;

    static_cast<void>(again);
    static_cast<void>(copy);
    static_cast<void>(templated);
    static_cast<void>(delegating);

    return 0;
}
} // namespace corpus
