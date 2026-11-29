/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.cpp
* Description: mind-the-ast CLI entry point.
*
* Comment: Nothing but the entry point. All behaviour lives in the cli module
*          and the libraries it drives.
********************************************************************************
*/

#include <cli/cli.hpp>

int main(int argc, char** argv)
{
    return mind_the_ast::run_cli(argc, argv);
}
