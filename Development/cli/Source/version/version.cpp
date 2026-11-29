/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: version.cpp
* Description: The name and the two versions, read from the header the build
*              generates.
********************************************************************************
*/

#include "version.hpp"

#include <version_values.hpp>

namespace mind_the_ast
{
    namespace version
    {
        std::string product()
        {
            return MIND_THE_AST_PRODUCT_NAME_STRING;
        }

        std::string tool()
        {
            return MIND_THE_AST_TOOL_VERSION_STRING;
        }

        std::string clang()
        {
            return MIND_THE_AST_CLANG_VERSION_STRING;
        }
    } // namespace version
} // namespace mind_the_ast
