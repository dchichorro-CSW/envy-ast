/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case nc_cpp_parameter_names.
********************************************************************************
*/

#include "shapes.hpp"

namespace corpus
{
    void create_rectangle(std::uint32_t height, std::uint32_t width)
    {
        static_cast<void>(height);
        static_cast<void>(width);
    }

    void measure(std::int32_t depth)
    {
        static_cast<void>(depth);
    }

    void Rectangle::draw(const Canvas& surface) //@ R412
    {
        static_cast<void>(surface);
    }
} // namespace corpus
