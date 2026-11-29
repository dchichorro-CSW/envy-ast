/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case nc_cpp_type_aliases.
********************************************************************************
*/

#include "aliases.hpp"

namespace corpus
{
    Count tally = 0; //@ R340

    std::int32_t scale = 1; //@ R345 R340

    void take(Index given) //@ R345
    {
        static_cast<void>(given);
    }

    Index measured(Count const given) //@ R345 R345
    {
        return given;
    }
} // namespace corpus
