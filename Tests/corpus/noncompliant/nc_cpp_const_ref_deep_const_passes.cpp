/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_deep_const_passes.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 read deeply (73.5): a pointer the object
 * holds is handed only to parameters that cannot write through it -- a pointer to const, a
 * const reference to a pointer to const -- or a const member hands back a pointer to const,
 * so the parameter's target could be const. Each function taking a reference stands beside
 * its twin taking a pointer, and both are reported.
 */
#include <cstdint>

namespace corpus
{
std::uint32_t sum(const std::uint8_t* source);
std::uint32_t sum(const std::uint8_t* source)
{
    return static_cast<std::uint32_t>(*source);
}

std::uint32_t sum_bound(const std::uint8_t* const& source);
std::uint32_t sum_bound(const std::uint8_t* const& source)
{
    return static_cast<std::uint32_t>(*source);
}

class Handle
{
public:
    const std::uint8_t* view() const&
    {
        return data_;
    }

    const std::uint8_t* view() const&& = delete;

private:
    std::uint8_t* data_ = nullptr;
};

struct Holder
{
    std::uint8_t* data;
};

std::uint32_t pass_ref(Holder& holder)          //@ R392
{
    return sum(holder.data);
}

std::uint32_t pass_ptr(Holder* holder)          //@ R392
{
    return sum(holder->data);
}

std::uint32_t bind_ref(Holder& holder)          //@ R392
{
    return sum_bound(holder.data);
}

std::uint32_t bind_ptr(Holder* holder)          //@ R392
{
    return sum_bound(holder->data);
}

std::uint8_t view_ref(Handle& handle)           //@ R392
{
    return *handle.view();
}

std::uint8_t view_ptr(Handle* handle)           //@ R392
{
    return *handle->view();
}
} // namespace corpus
