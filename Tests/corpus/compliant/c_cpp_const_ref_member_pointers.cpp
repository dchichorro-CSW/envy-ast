/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_member_pointers.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1's third exception through a pointer to
 * member: a member named by `->*` or `.*` is written, or a member function that is not
 * const is called through one, so the object is modified and its type cannot be const.
 * Until 2026-10-18 `p->*field = 5` read as an ordinary operand, `node.*field = 5` was not
 * seen as a write to node, a call through a pointer to member function was taken as
 * changing nothing, and `( &node )->*field = 5` was reported once the reference path
 * followed its addresses. Each function taking a reference stands beside its twin taking
 * a pointer, and neither is reported.
 */
#include <cstdint>

namespace corpus
{
struct Node
{
    std::uint32_t value;

    void bump()
    {
        ++value;
    }
};

void field_pointer(Node* node, std::uint32_t Node::*field)
{
    node->*field = 5U;
}

void field_reference(Node& node, std::uint32_t Node::*field)
{
    node.*field = 5U;
}

void field_address(Node& node, std::uint32_t Node::*field)
{
    (&node)->*field = 5U;
}

void method_pointer(Node* node, void (Node::*method)())
{
    (node->*method)();
}

void method_reference(Node& node, void (Node::*method)())
{
    (node.*method)();
}

void method_address(Node& node, void (Node::*method)())
{
    ((&node)->*method)();
}
} // namespace corpus
