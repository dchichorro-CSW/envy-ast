/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_escaping_member_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.3 (R343).
********************************************************************************
*/

/*
 * R343 compliant — MISRA C++:2023 Rule 6.8.3 where the object stored into dies no
 * later than the object whose address it takes:
 *
 *   - a member or element of a local declared in the same scope as the source,
 *     which the rule counts as the same lifetime;
 *   - a pointer parameter the function assigns before storing through it, which by
 *     then points at the function's own object -- the guard against reading every
 *     '*out' as the caller's;
 *   - a by-value parameter, which shares the body's scope;
 *   - a local reference, whose referent is not followed;
 *   - a member of '*this' given an address that is not the function's: a pointer it
 *     was passed, a static object's, or the object's own member;
 *   - std::addressof of an object with static storage duration.
 */
#include <cstdint>
#include <memory>

namespace corpus
{
struct Link
{
    std::int32_t* target;
};

std::int32_t g_value = 0;                       //@ R340

void same_scope()
{
    std::int32_t local = 0;
    Link         link{ nullptr }; //@ R302

    link.target = &local; //@ R302
    static_cast<void>(link);
}

void retargeted_first(std::int32_t** out)
{
    std::int32_t* own = nullptr;
    out               = &own; //@ R302
    std::int32_t local = 0;
    *out               = &local;
}

void by_value(std::int32_t const* given)
{
    std::int32_t local = 0;
    given              = &local; //@ R302 R302
    static_cast<void>(given);
}

void through_local_reference()
{
    std::int32_t  local   = 0;
    std::int32_t* holder  = nullptr;
    std::int32_t*& alias  = holder;
    alias                 = &local;
    static_cast<void>(holder);
}

class Cursor
{
public:
    void follow(std::int32_t* given)
    {
        position = given;
    }

    void follow_global()
    {
        position = std::addressof(g_value);
    }

    void follow_own()
    {
        position = &count;
    }

private:
    std::int32_t* position = nullptr;
    std::int32_t  count    = 0;
};
} // namespace corpus
