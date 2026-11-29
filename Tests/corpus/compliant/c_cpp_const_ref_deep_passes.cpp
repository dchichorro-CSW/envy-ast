/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_deep_passes.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1 read deeply (73.5): a pointer the object
 * holds, handed to a parameter through which the callee can write -- a pointer to
 * non-const, or a const reference to such a pointer -- or handed back by a const member
 * as a pointer or reference to non-const and written through, counts as the parameter
 * being used to modify an object. Each function taking a reference stands beside its twin
 * taking a pointer, and neither is reported; until 2026-10-18 the first of each pair was.
 */
#include <cstdint>

namespace corpus
{
void fill(std::uint8_t* target);
void fill(std::uint8_t* target)
{
    *target = 0U;
}

void fill_bound(std::uint8_t* const& target);
void fill_bound(std::uint8_t* const& target)
{
    *target = 0U;
}

class Handle
{
public:
    std::uint8_t* get() const&
    {
        return data_;
    }

    std::uint8_t* get() const&& = delete;

    std::uint8_t& at() const&
    {
        return *data_;
    }

    std::uint8_t& at() const&& = delete;

private:
    std::uint8_t* data_ = nullptr;
};

struct Holder
{
    std::uint8_t* data;
};

void pass_ref(Holder& holder)
{
    fill(holder.data);
}

void pass_ptr(Holder* holder)
{
    fill(holder->data);
}

void bind_ref(Holder& holder)
{
    fill_bound(holder.data);
}

void bind_ptr(Holder* holder)
{
    fill_bound(holder->data);
}

void write_returned_ref(Handle& handle)
{
    *handle.get() = 1U;
}

void write_returned_ptr(Handle* handle)
{
    *handle->get() = 1U;
}

void write_referred_ref(Handle& handle)
{
    handle.at() = 2U;
}

void write_referred_ptr(Handle* handle)
{
    handle->at() = 2U;
}
} // namespace corpus
