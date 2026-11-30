/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_ref_qualifier_pointer_members.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.4 (R344).
********************************************************************************
*/

/*
 * R344 non-compliant — MISRA C++:2023 Rule 6.8.4 beside a pointer member.
 *
 * What a pointer member points at is not part of the object, but the pointer member
 * itself is: a reference to it, or its address, designates a subobject of '*this' as
 * surely as an integer member would. So does an element of an array of pointers, as
 * long as it is the element that is handed back and not the value it holds. A member
 * with two return statements is asked about each, and one that designates a
 * subobject is enough. 'const &' alone is no answer without the rvalue overload. And
 * a class template asks the same of a pointer member whose type depends on its
 * parameter. The unmarked members beside them are the shapes fixed on 2026-10-18,
 * which must stay silent next to the ones that are reported.
 */
#include <cstdint>

namespace corpus
{
class Buffer
{
public:
    explicit Buffer(std::int32_t* storage) : table(storage)
    {
    }

    std::int32_t** address_of_pointer()                 //@ R344
    {
        return &table;
    }

    std::int32_t*& pointer_itself()                     //@ R344
    {
        return table;
    }

    std::int32_t* const& pointer_itself_const() const&  //@ R344
    {
        return table;
    }

    std::int32_t*& slot(std::int32_t index)             //@ R344
    {
        return slots[index];
    }

    std::int32_t** slot_address(std::int32_t index)     //@ R344
    {
        return &slots[index];
    }

    std::int32_t& either(bool own)                      //@ R344
    {
        if (own)
        {
            return spare;
        }

        return *table;
    }

    std::int32_t& pointee()
    {
        return *table;
    }

    std::int32_t* slot_value(std::int32_t index)
    {
        return slots[index];
    }

private:
    std::int32_t* table;
    std::int32_t* slots[2] = {nullptr, nullptr};
    std::int32_t  spare    = 0;
};

template <typename T>
class Owner
{
public:
    explicit Owner(T* storage) : data(storage)
    {
    }

    T** where()                                         //@ R344
    {
        return &data;
    }

    T& front()
    {
        return *data;
    }

private:
    T* data;
};

std::int32_t read_both(Owner<std::int32_t>& owner)
{
    return **owner.where() + owner.front();
}
} // namespace corpus
