/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_main_function_try_typed.cpp
* Description: Non-compliant C++ case: main function try typed.
********************************************************************************
*/

/*
 * Non-compliant — MISRA C++ Rule 18.3.1 and a main whose body is a function-try-block
 * with no handler that catches everything. check_main_catch_all has always had a branch
 * for this shape and nothing reached it until 2026-10-18: VisitFunctionDecl left before
 * the call for a body that is not a compound statement.
 */
#include <cstdint>
#include <stdexcept>

namespace corpus
{
std::int32_t work();
}

int main() //@ R429
try
{
    return corpus::work();
}
catch (const std::exception&)
{
    return 1;
}
