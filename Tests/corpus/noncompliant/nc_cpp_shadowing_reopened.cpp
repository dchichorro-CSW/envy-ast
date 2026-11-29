/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_shadowing_reopened.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.4.1 (R334).
********************************************************************************
*/

/*
 * R334 non-compliant — MISRA C++:2023 Rule 6.4.1 where the hidden variable belongs
 * to a scope the declaration is not written inside, and name lookup finds it all the
 * same:
 *
 *   - a namespace opened a second time is the same scope as the first;
 *   - the members of an unnamed or an inline namespace are found from the scope
 *     around it;
 *   - a member function defined outside its class is inner to the class (clause 5),
 *     and a function defined outside its namespace is inner to the namespace;
 *   - a variable a using-declaration brings in is treated as declared where the
 *     using-declaration is written.
 *
 * Each scope here closed at its own brace until 2026-10-17, and what it had declared
 * was forgotten.
 */
#include <cstdint>

namespace store
{
std::int32_t capacity = 8;                      //@ R340
}

namespace store
{
void reopened()
{
    std::int32_t capacity = 1;                  //@ R334 R302

    static_cast<void>(capacity);
}

void declared_here();
} // namespace store

void store::declared_here()
{
    std::int32_t capacity = 2;                  //@ R334 R302

    static_cast<void>(capacity);
}

namespace corpus
{
namespace
{
std::int32_t pending = 0;                       //@ R340
}

inline namespace current
{
std::int32_t revision = 0;                      //@ R340
}

void after_the_inner_namespaces()
{
    std::int32_t pending = 1;                   //@ R334
    std::int32_t revision = 2;                  //@ R334

    static_cast<void>(pending + revision);
}

class Meter
{
public:
    void reset();

private:
    std::int32_t reading = 0;
};

void Meter::reset()
{
    std::int32_t reading = 0;                   //@ R334 R302

    static_cast<void>(reading);
    this->reading = 0;
}

namespace limits
{
std::int32_t ceiling = 100;                     //@ R340
}

using limits::ceiling;

void after_the_using_declaration()
{
    std::int32_t ceiling = 50;                  //@ R334 R302

    static_cast<void>(ceiling);
}
} // namespace corpus
