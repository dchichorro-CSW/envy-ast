/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_declarations_basic.cpp
* Description: Non-compliant C++ case: declarations basic.
********************************************************************************
*/

/*
 * R303 / R305 / R327 / R346 non-compliant — MISRA C++:2023 Rules 0.1.2, 0.2.2,
 * 6.0.2 and 6.9.2. A returned value dropped on the floor; a named parameter the
 * body never reads; an array declared with external linkage and no size, so
 * nothing can be checked against it; and objects declared with the standard
 * integer type names, whose width the implementation chooses.
 *
 * Deliberately written in plain int and long: 6.9.2 is what this file is about,
 * and it is the one rule a fixture cannot avoid by being written well.
 */
#include <cstdint>

namespace corpus
{
extern int counters[];                      //@ R327 R346 R399
extern long timestamps[];                   //@ R327 R346 R399
extern unsigned int flags[];                //@ R327 R346 R399

std::int32_t produce();

void drop_results()
{
    produce();                              //@ R303
    produce();                              //@ R303
    produce();                              //@ R303
}

std::int32_t ignores_first(std::int32_t unused_value, std::int32_t used_value)  //@ R305
{
    return used_value;
}

std::int32_t ignores_both(std::int32_t first, std::int32_t second)  //@ R305 R305
{
    return 0;
}

int widthless(short narrow)                 //@ R346 R346
{
    return narrow;
}

} // namespace corpus