/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case c_cpp_odr_inline_alike.
********************************************************************************
*/

#include "one.hpp"

namespace corpus
{
    std::int32_t use_one()
    {
        const Holder holder{ 4 };

        return doubled(1) + checked(2) + where() + through_lambda(3) + holder.as<std::int32_t>() +
               holder.plain();
    }
} // namespace corpus
