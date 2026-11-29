/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_deep_copies.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1 read deeply (73.5): a pointer the object
 * holds, or a pointer into one of its arrays, copied into a pointer to non-const and
 * written through, or walked by a range-based for whose variable writes through each
 * element, counts as the parameter being used to modify an object. Each function taking a
 * reference stands beside its twin taking a pointer, and neither is reported; until
 * 2026-10-18 the first of each pair was.
 */
#include <cstdint>

namespace corpus
{
struct Item
{
    std::int32_t size;
};

struct Record
{
    std::uint8_t* data;
    std::uint8_t  bytes[4];
    Item*         items[2];
};

void copy_then_write_ref(Record& record)
{
    std::uint8_t* target = record.data;

    *target = 1U;
}

void copy_then_write_ptr(Record* record)
{
    std::uint8_t* target = record->data;

    *target = 1U;
}

void assign_then_write_ref(Record& record)
{
    std::uint8_t* target = nullptr;

    target  = record.data; //@ R302
    *target = 2U;
}

void assign_then_write_ptr(Record* record)
{
    std::uint8_t* target = nullptr;

    target  = record->data; //@ R302
    *target = 2U;
}

void decay_then_write_ref(Record& record)
{
    std::uint8_t* first = record.bytes;

    *first = 3U;
}

void decay_then_write_ptr(Record* record)
{
    std::uint8_t* first = record->bytes;

    *first = 3U;
}

void clear_items_ref(Record& record)
{
    for (Item* each : record.items)
    {
        each->size = 0;
    }
}

void clear_items_ptr(Record* record)
{
    for (Item* each : record->items)
    {
        each->size = 0;
    }
}
} // namespace corpus
