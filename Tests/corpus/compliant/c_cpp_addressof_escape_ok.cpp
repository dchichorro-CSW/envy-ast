/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_addressof_escape_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rules 6.8.2 and 6.8.3 (R342, R343).
********************************************************************************
*/

/*
 * R342 and R343 compliant — MISRA C++:2023 Rules 6.8.2 and 6.8.3 where the address is
 * taken with std::addressof of an object that outlives what receives it:
 *
 *   - R342: returned, the address of a static local, of the object a reference
 *     parameter refers to -- the caller's, which outlives the call -- and of a member
 *     of the object the member function was called on;
 *   - R343: stored, the address of a static local through a pointer parameter, and
 *     the address of the caller's object into a member.
 *
 * Each would be a finding were the object a local of the function, which
 * nc_cpp_addressof_escape.cpp pins.
 */
#include <cstdint>
#include <memory>

namespace corpus
{
class Holder
{
public:
    std::int32_t* own_count();
    void          remember(std::int32_t& given);

private:
    std::int32_t  count_  = 0;
    std::int32_t* target_ = nullptr;
};

std::int32_t* address_of_static()
{
    static std::int32_t kept = 0;               //@ R339

    return std::addressof(kept);
}

std::int32_t* address_of_referent(std::int32_t& given)
{
    return std::addressof(given);
}

std::int32_t* Holder::own_count()
{
    return std::addressof(count_);
}

void stored_static_through_parameter(std::int32_t** out)
{
    static std::int32_t kept = 0;               //@ R339

    *out = std::addressof(kept);
}

void Holder::remember(std::int32_t& given)
{
    target_ = std::addressof(given);
}
} // namespace corpus
