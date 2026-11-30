/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_aggregate_uninitialised.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 15.1.4 (R420).
********************************************************************************
*/

/*
 * R420 non-compliant — MISRA C++:2023 Rule 15.1.4 over an aggregate. An aggregate
 * has no constructor of its own to judge, so the amplification makes it accessible
 * as soon as an object of it is created, and a member is initialized only by a
 * default member initializer, by its type's constructor, or by an initializer on the
 * declaration. Each object below is created with none, so 'age' -- and in the last
 * two every member -- holds no value yet: a local, an array of them, and two
 * new-expressions.
 *
 * None of these was reported until 2026-10-17.
 */
#include <cstdint>
#include <string>

namespace corpus
{
struct Record
{
    std::string  name;
    std::int32_t age;
    std::int32_t income{ 1000 };
};

struct Point
{
    std::int32_t x;
    std::int32_t y;
};

std::int32_t created_without_initializers()
{
    Record  one;                                //@ R420
    Record  several[2];                         //@ R420 R399
    Record* made   = new Record;                //@ R420 R456
    Point*  points = new Point[3];              //@ R420 R456

    const std::int32_t result = one.income + several[0].income + made->income + points[0].x;

    delete made;                                //@ R456
    delete[] points;                            //@ R456

    return result;
}
} // namespace corpus
