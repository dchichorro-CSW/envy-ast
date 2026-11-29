/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pp_macros.cpp
* Description: Non-compliant case for R445, R446 and R447.
********************************************************************************
*/

/*
 * R445 / R446 / R447 non-compliant — MISRA C++:2023 Rules 19.3.1, 19.3.2, 19.3.3.
 * The stringizing and token-pasting operators are used at all (19.3.1); a
 * parameter following # is immediately followed by ## (19.3.2), where the order
 * of application is unspecified; and a parameter is used both as an operand of
 * those operators and on its own (19.3.3), so one argument produces two different
 * texts within a single expansion.
 */
#include <cstdint>
#define STRINGIZE(value)       #value                   //@ R445
#define CONCAT(left, right)    left ## right            //@ R445
#define TAGGED(first, second)  #first ## second         //@ R445 R446
#define DESCRIBE(name)         #name " is " name        //@ R445 R447

// 19.3.3's condition is about the argument: the parameter must be one that is itself
// subject to further macro replacement, so the macro has to be invoked with a macro to
// violate it. TXT is one.
#define TXT                    "value"

namespace corpus
{
const char* describe()
{
    return DESCRIBE(TXT);
}

std::int32_t placeholder(std::int32_t value)
{
    return value;
}

} // namespace corpus