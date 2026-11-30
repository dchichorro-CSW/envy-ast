/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_param_pointer_members.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1 read deeply. A pointer the object holds,
 * copied out and written through, counts as the parameter being used to modify an object,
 * as it does for MISRA C Rule 8.13. Each of these compiles with the parameter pointing at
 * const -- the shallow reading would report them -- and the user took the deep one on
 * 2026-10-17 (73.1); a reference parameter reads it alike since 2026-10-18
 * (c_cpp_const_ref_deep_*.cpp).
 */
#include <cstdint>

namespace corpus
{
struct Item
{
    std::int32_t size;
};

struct Shelf
{
    Item* pointers[2];
    Item* first;
};

void clear_pointed(Shelf* shelf)
{
    for (Item* each : shelf->pointers)
    {
        each->size = 0;
    }
}

void clear_first(Shelf* shelf)
{
    shelf->first->size = 0;
}

void clear_copy(Shelf* shelf)
{
    Item* item = shelf->first;

    item->size = 0;
}
} // namespace corpus
