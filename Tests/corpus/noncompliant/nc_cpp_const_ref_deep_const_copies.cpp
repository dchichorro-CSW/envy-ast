/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_deep_const_copies.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 read deeply (73.5): a pointer the object
 * holds, or a pointer into one of its arrays, is copied only into a pointer to const, or
 * walked by a range-based for whose variable is one, so nothing can be written through it
 * and the parameter's target could be const. Each function taking a reference stands beside
 * its twin taking a pointer, and both are reported.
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

std::uint8_t copy_ref(Record& record)           //@ R392
{
    const std::uint8_t* view = record.data;

    return *view;
}

std::uint8_t copy_ptr(Record* record)           //@ R392
{
    const std::uint8_t* view = record->data;

    return *view;
}

std::uint8_t decay_ref(Record& record)          //@ R392
{
    const std::uint8_t* first = nullptr;

    first = record.bytes; //@ R302

    return *first;
}

std::uint8_t decay_ptr(Record* record)          //@ R392
{
    const std::uint8_t* first = nullptr;

    first = record->bytes; //@ R302

    return *first;
}

std::int32_t total_ref(Record& record)          //@ R392
{
    std::int32_t total = 0;

    for (const Item* each : record.items)
    {
        total += each->size;
    }

    return total;
}

std::int32_t total_ptr(Record* record)          //@ R392
{
    std::int32_t total = 0;

    for (const Item* each : record->items)
    {
        total += each->size;
    }

    return total;
}
} // namespace corpus
