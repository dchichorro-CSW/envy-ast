/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_declarations.cpp
* Description: Non-compliant C++ case: declarations.
********************************************************************************
*/

/*
 * R403 / R400 / R406 / R407 non-compliant — MISRA C++:2023 Rules 11.6.3, 11.3.2,
 * 12.2.3 and 12.3.1. An implicit enumerator repeating a value given explicitly
 * elsewhere in the same list; a declaration with three levels of pointer
 * indirection; a named single-bit bit-field of signed type, which cannot hold the
 * zero and one its declaration suggests; and the union keyword, where writing one
 * member and reading another is undefined and nothing marks which is active.
 */
#include <cstdint>
namespace corpus
{
enum Colours                                //@ R394 R395
{
    red    = 1,
    green  = 2,
    yellow,                                 //@ R403
    blue   = 3
};

std::int32_t deref(std::int32_t*** value)                     //@ R392 R400
{
    return ***value;
}

struct Flags
{
    std::int32_t  enabled : 1;              //@ R406 R404
    std::uint32_t mode  : 2;                //@ R404
};

union Payload                               //@ R407
{
    std::int32_t   as_integer;
    float as_float;
};

std::int32_t use(Flags f, Payload p)
{
    return f.enabled + f.mode + p.as_integer; //@ R351
}

} // namespace corpus