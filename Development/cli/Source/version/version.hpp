/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: version.hpp
* Description: The product name, its version and the Clang/LLVM version, each
*              stated once.
*
* Comment: Every output that names a version -- `--version`, the SARIF driver,
*          the HTML footer and the evidence -- asks here, and here answers from
*          the build.
********************************************************************************
*/

#pragma once

#include <string>

namespace mind_the_ast
{
    namespace version
    {
        /**
         * @brief  The product's name, as every output that names the product prints it.
         * @return The name, stated once in version.hpp.in until P3 settles it.
         */
        std::string product();

        /**
         * @brief  The version of this build of mind-the-ast.
         * @return The project version, as CMake's project() states it.
         */
        std::string tool();

        /**
         * @brief  The version of the Clang/LLVM libraries linked into this build.
         * @return The package version find_package(Clang) reported.
         */
        std::string clang();
    } // namespace version
} // namespace mind_the_ast
