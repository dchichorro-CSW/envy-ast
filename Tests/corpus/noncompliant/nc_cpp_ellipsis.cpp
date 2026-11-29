/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_ellipsis.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 8.2.11 (R369).
********************************************************************************
*/

/*
 * R369 non-compliant — MISRA C++:2023 Rule 8.2.11, an argument passed through an
 * ellipsis whose type cannot survive it.
 *
 * This case has a fixture of its own because **Clang rejects every form the rule
 * forbids**: a class with a non-trivial destructor, with non-trivial copy or move
 * operations, or with a virtual function all produce "cannot pass object of
 * non-trivial type through variadic function", which is an error rather than a
 * warning. Clang recovers and the detector fires on the recovered tree, so the
 * rule is checkable — but every finding it can ever produce is also a build
 * failure, which is worth knowing before anyone counts on it in a report. The
 * error is kept out of the other cast fixtures for that reason.
 *
 * A POD argument, which the rule permits, compiles and is in c_cpp_casts.cpp.
 */
#include <cstdint>

namespace corpus
{
class Guard
{
public:
    ~Guard() //@ R415
    {
    }
};

class Polymorphic
{
public:
    virtual ~Polymorphic() = default;
};

void takes_ellipsis(std::int32_t count, ...);

void passes_non_trivial_destructor()
{
    Guard guard;
    takes_ellipsis(1, guard);               //@ R369
}

void passes_polymorphic()
{
    Polymorphic object;
    takes_ellipsis(1, object);              //@ R369
}

} // namespace corpus