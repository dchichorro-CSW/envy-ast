/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_member_pointers.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 through a pointer to member that only
 * reads: a member named by `->*` or `.*` is read, or a const member function is called
 * through one, so the parameter's target could be const. A pointer to member applied to
 * the object names a part of it since 2026-10-18, and a call through a pointer to member
 * function reads the function's own qualifier; these stay reported. Each function taking
 * a reference stands beside its twin taking a pointer.
 */
#include <cstdint>

namespace corpus
{
struct Node
{
    std::uint32_t value;

    std::uint32_t twice() const
    {
        return value * 2U;
    }
};

std::uint32_t field_pointer(Node* node, std::uint32_t Node::*field)          //@ R392
{
    return node->*field;
}

std::uint32_t field_reference(Node& node, std::uint32_t Node::*field)        //@ R392
{
    return node.*field;
}

std::uint32_t field_address(Node& node, std::uint32_t Node::*field)          //@ R392
{
    return (&node)->*field;
}

std::uint32_t method_pointer(Node* node, std::uint32_t (Node::*method)() const)    //@ R392
{
    return (node->*method)();
}

std::uint32_t method_reference(Node& node, std::uint32_t (Node::*method)() const)  //@ R392
{
    return (node.*method)();
}
} // namespace corpus
