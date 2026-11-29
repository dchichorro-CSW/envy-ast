/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_deep_reads.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 read deeply (73.5): a pointer the object
 * holds is read and only read through -- dereferenced, indexed, followed to a second
 * pointer and read there -- so nothing in the function modifies an object through the
 * parameter, and its target could be const. Each function taking a reference stands beside
 * its twin taking a pointer, and both are reported, as both were before the deep reading
 * reached references: the two paths agree in this direction too.
 */
#include <cstdint>

namespace corpus
{
struct Buffer
{
    std::uint8_t* data;
};

struct Slot
{
    std::int32_t** cell;
};

std::uint8_t first_ref(Buffer& buffer)          //@ R392
{
    return *buffer.data;
}

std::uint8_t first_ptr(Buffer* buffer)          //@ R392
{
    return *buffer->data;
}

std::uint8_t second_ref(Buffer& buffer)         //@ R392
{
    return buffer.data[1];
}

std::uint8_t second_ptr(Buffer* buffer)         //@ R392
{
    return buffer->data[1];
}

std::int32_t cell_ref(Slot& slot)               //@ R392
{
    return **slot.cell;
}

std::int32_t cell_ptr(Slot* slot)               //@ R392
{
    return **slot->cell;
}
} // namespace corpus
