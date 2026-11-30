/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_ctor_members.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1 read deeply (73.5), in a constructor's
 * initializer list: a pointer the object holds is copied into a member that is a pointer to
 * non-const, or bound to a member that is a reference to such a pointer, which counts as the
 * parameter being used to modify an object -- as it does in a body. Until 2026-10-18 the
 * initializer list was asked only whether it named the parameter, so both constructors of
 * each pair were reported; neither is now.
 */
#include <cstdint>

namespace corpus
{
struct Holder
{
    std::uint8_t* data;
};

class ViewRef
{
public:
    explicit ViewRef(Holder& holder) : data_(holder.data)
    {
    }

    void clear()
    {
        *data_ = 0U;
    }

private:
    std::uint8_t* data_;
};

class ViewPtr
{
public:
    explicit ViewPtr(Holder* holder) : data_(holder->data)
    {
    }

    void clear()
    {
        *data_ = 0U;
    }

private:
    std::uint8_t* data_;
};

class SlotRef
{
public:
    explicit SlotRef(Holder& holder) : slot_(holder.data)
    {
    }

    void clear()
    {
        *slot_ = 0U;
    }

private:
    std::uint8_t* const& slot_;
};

class SlotPtr
{
public:
    explicit SlotPtr(Holder* holder) : slot_(holder->data)
    {
    }

    void clear()
    {
        *slot_ = 0U;
    }

private:
    std::uint8_t* const& slot_;
};
} // namespace corpus
