/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case c_cpp_odr_inline_alike.
********************************************************************************
*/

#include "two.hpp"

namespace corpus
{
    // Does not use Holder::as, so its body is never parsed in this unit.
    std::int32_t use_two()
    {
        const Holder holder{ 4 };

        return doubled(1) + checked(2) + where() + through_lambda(3) + holder.plain();
    }
} // namespace corpus
