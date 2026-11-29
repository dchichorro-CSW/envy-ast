/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pp_forms.cpp
* Description: Non-compliant C++ case: preprocessor forms.
********************************************************************************
*/

/*
 * R436 / R438 / R450 / R452 non-compliant — MISRA C++:2023 Rules 19.0.2, 19.0.4,
 * 19.6.1 and 21.2.2. A function-like macro where a function would do; a #undef
 * releasing a macro that another file defined; a pragma, whose every effect is
 * implementation-defined; and the C string-handling functions, which depend on a
 * terminator and a destination size that no function taking a bare pointer can
 * check.
 *
 * Note the two macros that are *not* reported by 19.0.2: the rule excepts what a
 * function cannot do, which is expanding __LINE__, __FILE__ or __func__ and using
 * the stringize and token-paste operators.
 */
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "ppdir/pp_guarded_macro.h"

#pragma pack(push)                          //@ R450

#define SQUARE(x)   ((x) * (x))             //@ R436
#define WHERE()     __FILE__                
#define NAME(x)     #x                      //@ R445

#undef PROJECT_WIDTH                        //@ R438

namespace corpus
{
std::size_t length_of(const char* text)
{
    return std::strlen(text);               //@ R452
}

std::int32_t compare(const char* a, const char* b)
{
    return std::strcmp(a, b);               //@ R452
}

std::int32_t as_number(const char* text)
{
    return static_cast<std::int32_t>(std::strtol(text, nullptr, 10));   //@ R452
}

std::int32_t squared(std::int32_t v)
{
    return SQUARE(v);
}

const char* where()
{
    return WHERE();
}

const char* name()
{
    return NAME(corpus);
}
} // namespace corpus

#pragma pack(pop)                           //@ R450
