/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case c_cpp_odr_files_preprocessor.
********************************************************************************
*/

#include "two.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        std::int32_t count = first_slot;

        return counted(&count) + ((origin()[0] == 'c') ? 1 : 0) +
               ((built_for()[0] == 'b') ? 1 : 0);
    }
} // namespace corpus
