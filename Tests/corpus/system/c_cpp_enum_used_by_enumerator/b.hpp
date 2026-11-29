/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.hpp
* Description: Header of the whole-program case c_cpp_enum_used_by_enumerator.
********************************************************************************
*/

#ifndef CORPUS_ENUM_USED_B_HPP
#define CORPUS_ENUM_USED_B_HPP

#include <cstdint>

namespace corpus
{
    enum class Mode : std::int32_t
    {
        Off,
        On
    };

    bool is_on(Mode mode);
}

#endif
