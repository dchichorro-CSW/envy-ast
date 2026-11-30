/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case c_cpp_one_definition.
********************************************************************************
*/

#include "shared.hpp"

namespace corpus
{
    /* An explicit instantiation definition, in a file that is not the one holding
       the template. This is how a library keeps a template's code out of every
       unit that uses it, and it defines nothing that was not already written in
       shared.hpp. */
    template class Box<std::int32_t>;

    std::int32_t use_two()
    {
        const Sample taken{ 1, 2 };
        const Box<std::int32_t> boxed(taken.second);

        return (scaled(boxed.get()) + twice(shared)) + Trait<double>::weight;
    }
} // namespace corpus
