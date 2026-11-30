/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_aggregate_initialised.cpp
* Description: Compliant case for MISRA C++:2023 Rule 15.1.4 (R420).
********************************************************************************
*/

/*
 * R420 compliant — MISRA C++:2023 Rule 15.1.4 over aggregates whose members are all
 * initialized when an object of them is created:
 *
 *   - the declaration has an initializer: braces, an empty list after '=', or a
 *     value-initialized temporary;
 *   - a new-expression has one: braces or parentheses;
 *   - each member carries a default member initializer, or its type runs a
 *     constructor of its own;
 *   - the aggregate has no data member at all, or is a union.
 *
 * An object of static storage duration declared with no initializer is left out on
 * purpose: it is zero-initialized, which the amplification does not mention, and the
 * user kept it unasked on 2026-10-17 (73.1). No fixture pins either answer.
 */
#include <cstdint>
#include <string>

namespace corpus
{
struct Record
{
    std::string  name;
    std::int32_t age;
};

struct Settled
{
    std::string  name;
    std::int32_t age = 0;
};

struct Empty
{
};

union Word                                      //@ R407
{
    std::int32_t whole;
    float        real;
};

std::int32_t created_with_initializers()
{
    Record        braced{};
    Record        listed = {};
    Record        valued = Record();
    Record*       made   = new Record{};        //@ R456
    Record*       parens = new Record();        //@ R456
    Settled       settled;
    Empty         nothing;
    Word          word;

    word.whole = 1;

    const std::int32_t result =
        braced.age + listed.age + valued.age + made->age + parens->age + settled.age + word.whole;

    static_cast<void>(nothing);
    delete made;                                //@ R456
    delete parens;                              //@ R456

    return result;
}
} // namespace corpus
