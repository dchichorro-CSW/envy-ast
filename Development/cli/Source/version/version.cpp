/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: version.cpp
* Description: The name, the two versions and the build's own facts, read from
*              the headers the build generates.
********************************************************************************
*/

#include "version.hpp"

#include <build_stamp.hpp>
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

        std::string built()
        {
            return MIND_THE_AST_BUILD_DATE_STRING;
        }

        std::string commit()
        {
            return MIND_THE_AST_BUILD_COMMIT_STRING;
        }

        std::string platform()
        {
            return MIND_THE_AST_PLATFORM_STRING;
        }

        std::string compiler()
        {
            return MIND_THE_AST_COMPILER_STRING;
        }
    } // namespace version
} // namespace mind_the_ast
