/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case c_cpp_type_aliases.
********************************************************************************
*/

#include "aliases.hpp"

namespace corpus
{
    void take(Index const given)
    {
        static_cast<void>(given);
    }

    Count measured(Index given)
    {
        return given;
    }

    template<typename T, EnableIfIntegral<T>>
    Count picked(const T& given)
    {
        return static_cast<Count>(given);
    }

    template<typename T, EnableIfFloating<T>>
    double picked(const T& given)
    {
        return static_cast<double>(given);
    }

    Count exercise(Index given)
    {
        return picked(given) + static_cast<Count>(picked(1.0));
    }
} // namespace corpus
