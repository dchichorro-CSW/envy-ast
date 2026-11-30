/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_special_members.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 15.0.2 and 18.3.1 (R416, R429).
********************************************************************************
*/

/*
 * R416 / R429 non-compliant — MISRA C++:2023 Rules 15.0.2 and 18.3.1.
 *
 * 15.0.2: a user-provided copy or move member should have the signature the
 * language expects of it. Each departure costs something concrete. A copy
 * constructor taking a non-const reference cannot copy a temporary or a const
 * object. A move that is not noexcept is *not used* by the standard containers
 * when they reallocate — they fall back to copying, to keep the guarantee they
 * offer — so the moves written here are quietly not the ones performed. An
 * assignment returning something other than a reference breaks chaining, and one
 * that is not lvalue-ref-qualified permits assigning to a temporary.
 *
 * 18.3.1: an exception escaping main ends the program in an implementation-
 * defined way, and whether the stack is unwound first is decided by the toolchain
 * rather than by the program.
 */
#include <cstdint>

namespace corpus
{
class NonConstCopy
{
public:
    NonConstCopy(NonConstCopy& other);                          //@ R416 R415
};

class ThrowingMove
{
public:
    ThrowingMove(ThrowingMove&& other);                         //@ R416 R415
};

class ReturnsByValue
{
public:
    ReturnsByValue operator=(ReturnsByValue const& other) &;    //@ R416 R415
};

class Unqualified
{
public:
    // Two departures at once, and two findings: no lvalue-ref-qualifier, so this
    // can be called on a temporary, and no noexcept, so containers will copy.
    Unqualified& operator=(Unqualified&& other);                //@ R416 R416 R415
};

void work();
} // namespace corpus

int main()                                                      //@ R429
{
    corpus::work();

    return 0;
}
