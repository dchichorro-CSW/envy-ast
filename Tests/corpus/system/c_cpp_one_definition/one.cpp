/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case c_cpp_one_definition.
********************************************************************************
*/

#include "shared.hpp"

namespace corpus
{
    /* A partial specialization, written in a different file from the primary
       template it specializes. A different entity, not a second definition. */
    template<typename T>
    struct Trait<T*>
    {
        static constexpr std::int32_t weight = 1;
    };

    std::int32_t use_one()
    {
        const Sample taken{ 1, 2 };

        return (scaled(taken.first) + twice(shared)) + Trait<std::int32_t*>::weight;
    }
} // namespace corpus
