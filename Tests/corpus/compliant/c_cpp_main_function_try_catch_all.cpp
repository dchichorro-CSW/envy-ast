/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_main_function_try_catch_all.cpp
* Description: Compliant C++ case: main function try catch all.
********************************************************************************
*/

/*
 * Compliant — MISRA C++ Rule 18.3.1 and a main whose body is a function-try-block with a
 * handler that catches everything, the form the guideline's own text points to. Asked
 * since 2026-10-18; check_main_catch_all's branch for it was unreachable before.
 */
#include <cstdint>
#include <stdexcept>

namespace corpus
{
std::int32_t work();
}

int main()
try
{
    return corpus::work();
}
catch (const std::exception&)
{
    return 1;
}
catch (...)
{
    return 2;
}
