/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_shadowing_global.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.4.1 (R334).
********************************************************************************
*/

/*
 * R334 non-compliant — MISRA C++:2023 Rule 6.4.1 against the global scope, which
 * the amplification makes the outermost of all and whose rationale names: the rule
 * stops a global variable's name being reused for a local one.
 *
 * Every declaration marked below hides a variable, or the enumerator of an unscoped
 * enumeration, that the global scope declared before it: a local, a parameter, a
 * data member, a namespace variable, a member of an unnamed namespace -- the
 * standard's own example of that one -- and a lambda's parameter.
 *
 * None of them was reported until 2026-10-17: the scope stack began at the first
 * namespace, block or class, and a name declared at file scope was in no scope.
 */
#include <cstdint>

std::int32_t g_level = 0;                       //@ R340 R328

enum Mode { idle, busy };                       //@ R395

void local_hides_a_global()                     //@ R328
{
    std::int32_t g_level = 1;                   //@ R334 R302

    static_cast<void>(g_level);
}

void parameter_hides_a_global(std::int32_t g_level) //@ R334 R328
{
    static_cast<void>(g_level);
}

void local_hides_an_enumerator()                //@ R328
{
    const std::int32_t busy = 2;                //@ R334

    static_cast<void>(busy);
}

struct Gauge                                    //@ R328
{
    std::int32_t g_level;                       //@ R334
};

namespace corpus
{
std::int32_t g_level = 3;                       //@ R334 R340
}

namespace
{
std::int32_t idle = 4;                          //@ R334 R340
}

std::int32_t lambda_parameter_hides_a_global()  //@ R328
{
    const auto twice = [](std::int32_t g_level) { return g_level * 2; }; //@ R334

    return twice(3);
}
