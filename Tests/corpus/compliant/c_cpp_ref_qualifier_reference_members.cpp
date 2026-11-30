/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_ref_qualifier_reference_members.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.4 (R344).
********************************************************************************
*/

/*
 * R344 compliant — MISRA C++:2023 Rule 6.8.4 and a member that is a reference.
 *
 * A reference member is not an object of its own: it names an object somebody else
 * owns, which outlives the temporary the member function might be called on. So
 * handing back what it refers to — the referent, its address, a member of it, or a
 * reference member of a subobject — designates no part of '*this', and the rule does
 * not apply. The standard's own example says so of such a member, and is the first
 * class here, written afresh: an lvalue-qualified accessor of a subobject, a
 * const-qualified one beside its rvalue overload, an accessor of the reference member
 * that needs no qualifier, and a const-qualified function returning 'this' beside a
 * deleted rvalue overload of the same parameters. A class template whose member's
 * type is its parameter holds a reference when the parameter is one, and the only
 * instantiation here makes it one, so its accessor hands back a referent too. Until
 * 2026-10-18 every accessor of a reference member was reported, and the template's at
 * its pattern.
 */
#include <cstdint>

namespace corpus
{
struct Gauge
{
    std::int32_t  level;
    std::int32_t& source;

    std::int32_t& own_level() &
    {
        return level;
    }

    const std::int32_t& own_level_const() const&
    {
        return level;
    }

    std::int32_t own_level_const() &&
    {
        return level;
    }

    std::int32_t& source_value()
    {
        return source;
    }

    const Gauge* self() const&
    {
        return this;
    }

    void self() const&& = delete;
};

struct Reading
{
    std::int32_t  value;
    std::int32_t& alias;
};

class Probe
{
public:
    Probe(std::int32_t& target, Reading& outside) : bound(target), held{0, target}, linked(outside)
    {
    }

    std::int32_t& referent()
    {
        return bound;
    }

    std::int32_t* address_of_referent()
    {
        return &bound;
    }

    std::int32_t& alias_of_subobject()
    {
        return held.alias;
    }

    std::int32_t& member_of_referent()
    {
        return linked.value;
    }

    std::int32_t* address_through_referent()
    {
        return &linked.alias;
    }

private:
    std::int32_t& bound;
    Reading       held;
    Reading&      linked;
};

template <typename T>
class Handle
{
public:
    explicit Handle(T target) : held(target)
    {
    }

    T& get()
    {
        return held;
    }

private:
    T held;
};

std::int32_t read_through(std::int32_t& target)
{
    Handle<std::int32_t&> handle(target);

    return handle.get();
}
} // namespace corpus
