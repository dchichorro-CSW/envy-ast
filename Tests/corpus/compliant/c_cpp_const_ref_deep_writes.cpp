/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_deep_writes.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1 read deeply, the user's decision of
 * 2026-10-17 (73.5): writing through a pointer the object holds counts as the parameter
 * being used to modify an object, and since 2026-10-18 a reference parameter reads it as a
 * pointer parameter always has. Each function taking a reference stands beside its twin
 * taking a pointer, and neither is reported; until then the first of each pair was. The
 * object itself is not written, so each compiles with the target const -- which is the
 * shallow reading, not the one taken.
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

struct Frame
{
    Buffer inner;
};

void clear_ref(Buffer& buffer)
{
    *buffer.data = 0U;
}

void clear_ptr(Buffer* buffer)
{
    *buffer->data = 0U;
}

void clear_cell_ref(Slot& slot)
{
    **slot.cell = 0;
}

void clear_cell_ptr(Slot* slot)
{
    **slot->cell = 0;
}

void clear_inner_ref(Frame& frame)
{
    *frame.inner.data = 0U;
}

void clear_inner_ptr(Frame* frame)
{
    *frame->inner.data = 0U;
}

void clear_pointed_ref(std::int32_t*& pointer)
{
    *pointer = 0;
}

void clear_pointed_ptr(std::int32_t** pointer)
{
    **pointer = 0;
}
} // namespace corpus
