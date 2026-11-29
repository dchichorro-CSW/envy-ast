/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: second.cpp
* Description: Source file of the whole-program case c_cpp_unnamed_namespace_shared.
********************************************************************************
*/

#include "shared.hpp"

#include <cstdint>

namespace corpus_shared
{
    std::int32_t second()
    {
        return shared_helper() + first();
    }
}
