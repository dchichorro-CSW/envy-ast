/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case c_cpp_local_entities.
********************************************************************************
*/

/* The same defect in the other name space, and it needed no new code to fix.
 *
 * A block-scope OBJECT has had no_linkage recorded since long before the tag
 * half existed -- and nothing read it on the C++ side, so a local object and a
 * file-scope static of the same name were one entity in the grouping. They were
 * reported as one entity declared with two different types (R331) written
 * through two different aliases (R345), the second of the two being EMPTY:
 * the local branch fills no type spelling at all, which is the tell that the
 * pair were never two declarations of anything.
 *
 * Global namespace scope on both, deliberately: a name inside `corpus` would
 * qualify as `corpus::tally` while the local one qualifies as bare `tally` --
 * Clang does not name the enclosing function -- and the two would not have met.
 * Everything marked below is that decision's price: two functions at global
 * scope draw R328 and R337, and the static draws R338 and R340.
 *
 * Measured with the grouping fix disabled, this file alone produced R331 and
 * R345 at the local declaration, and alpha.hpp/beta.hpp produced R330 and R332
 * twice over -- once for the local class and once for the local enumeration,
 * which is scoped and still had no linkage. Six findings, three shapes, none of
 * them a defect in this code.
 */
#include <cstdint>

static std::int32_t tally = 0; //@ R338 R340

std::int32_t counted(std::int32_t given) //@ R328 R337
{
    std::int32_t tally = given; //@ R334 -- hides the file-scope 'tally' above

    return tally;
}

std::int32_t total(void) //@ R328 R337
{
    return tally + counted(1);
}
