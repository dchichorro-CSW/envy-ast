/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_shadowing.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.4.1 (R334).
********************************************************************************
*/

/*
 * R334 non-compliant — MISRA C++:2023 Rule 6.4.1. A variable declared in an inner
 * scope must not hide one declared in an outer scope.
 *
 * Where it does, a reference that reads as though it names the outer variable
 * silently names the inner one, and telling them apart means holding the whole
 * scope structure in mind.
 *
 * The amplification lists six ways a scope is introduced, and the cases below walk
 * them: the global scope, a block, a class, a member function's body inside its
 * class, and a selection or iteration statement. Data members, parameters and the
 * enumerators of an unscoped enumeration all count as variable declarations.
 */
#include <cstdint>

namespace corpus
{
std::int32_t shared = 0;                    //@ R340

enum Colours { RED, GREEN, BLUE };          //@ R395

void hides_a_namespace_variable()
{
    std::int32_t shared = 1;                //@ R334 R302

    static_cast<void>(shared);
}

// The parameter is never used, precisely because the inner declaration hides it —
// which is Rule 0.2.2's finding and a good illustration of what shadowing costs.
void hides_a_parameter(std::int32_t given)  //@ R305
{
    {
        std::int32_t given = 2;             //@ R334 R302

        static_cast<void>(given);
    }
}

void hides_an_enumerator()
{
    std::int32_t RED = 3;                   //@ R334 R302

    static_cast<void>(RED);
}

class Holder
{
public:
    // A parameter of an ordinary member function is not the constructor exception.
    void store(std::int32_t held)           //@ R334
    {
        static_cast<void>(held);
    }

    std::int32_t compute()
    {
        // A member function's body is an inner scope of its class, so a local here
        // hides a data member.
        std::int32_t held = 4;              //@ R334

        return held;
    }

private:
    std::int32_t held = 0;
};

void hides_inside_a_condition(std::int32_t given)
{
    if (given > 0)
    {
        std::int32_t given = 5;             //@ R334 R302

        static_cast<void>(given);
    }
}
} // namespace corpus
