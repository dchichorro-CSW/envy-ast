/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_ref_qualifier_pointer_members.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.4 (R344).
********************************************************************************
*/

/*
 * R344 compliant — MISRA C++:2023 Rule 6.8.4 and what a pointer member leads to.
 *
 * The rule asks for ref-qualification only where a return expression designates
 * 'this', '*this' or a subobject of '*this'. A pointer member is a subobject, but
 * neither its value nor anything reached through that value is: the pointee, an
 * element the pointer indexes, a member of the object it points at and the address of
 * any of them all belong to whatever the pointer was set to. None of the members
 * below is ref-qualified and none of them is asked to be. Until 2026-10-18 the walk
 * followed a dereference, a subscript and a member access down to 'this' without
 * asking whether a step read a pointer, and reported every one of these — among them
 * the shape of a dynamic array's operator[], begin, end, front and back over the
 * pointer it owns, which the class template at the end has.
 */
#include <cstdint>

namespace corpus
{
struct Sample
{
    std::int32_t reading;
    std::int32_t weight;
};

class Window
{
public:
    Window(Sample* first, std::int32_t* values) : samples(first), table(values)
    {
    }

    std::int32_t& pointee()
    {
        return *table;
    }

    std::int32_t& element(std::int32_t index)
    {
        return table[index];
    }

    std::int32_t* pointer_value()
    {
        return table;
    }

    const std::int32_t* pointer_value_const() const
    {
        return table;
    }

    std::int32_t& through_arrow()
    {
        return samples->weight;
    }

    std::int32_t& element_member(std::int32_t index)
    {
        return samples[index].reading;
    }

    std::int32_t* address_of_element(std::int32_t index)
    {
        return &table[index];
    }

    std::int32_t* address_of_pointee()
    {
        return &*table;
    }

    Sample* member_pointer_value() const
    {
        return this->samples;
    }

    std::int32_t* slot_value(std::int32_t index)
    {
        return slots[index];
    }

private:
    Sample*       samples;
    std::int32_t* table;
    std::int32_t* slots[2] = {nullptr, nullptr};
};

template <typename T>
class Series
{
public:
    explicit Series(T* storage, std::int32_t length) : data(storage), size(length)
    {
    }

    T& operator[](std::int32_t index)
    {
        return data[index];
    }

    T* begin()
    {
        return data;
    }

    T* end()
    {
        return data + size;
    }

    T& front()
    {
        return *data;
    }

    T& back()
    {
        return data[size - 1];
    }

private:
    T*           data;
    std::int32_t size;
};

std::int32_t total(Series<std::int32_t>& series)
{
    const bool empty = series.begin() == series.end();

    return empty ? 0 : (series[0] + series.front() + series.back());
}
} // namespace corpus
