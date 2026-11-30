/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_operator_calls.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1's second exception through a call of a
 * lambda, a function object or a std::function: the parameter, or its address, is passed
 * to a parameter that is a reference or pointer to non-const. Such a call is a member
 * operator whose object is argument 0, and until 2026-10-18 its arguments were paired
 * with the parameters from 0 -- `set( &node, 5 )` read `&node` against the `uint32_t`
 * after the pointer it lands in, and every one of these was reported. Each function
 * taking a reference stands beside its twin taking a pointer.
 */
#include <cstdint>
#include <functional>

namespace corpus
{
struct Node
{
    std::uint32_t value;
};

struct Setter
{
    void operator()(Node& node, std::uint32_t value) const
    {
        node.value = value;
    }
};

void lambda_address(Node& node)
{
    const auto set = [](Node* target, std::uint32_t value) { target->value = value; };

    set(&node, 5U);
}

void lambda_pointer(Node* node)
{
    const auto set = [](Node* target, std::uint32_t value) { target->value = value; };

    set(node, 5U);
}

void lambda_reference(Node& node)
{
    const auto set = [](Node& target, std::uint32_t value) { target.value = value; };

    set(node, 6U);
}

void functor_reference(Node& node)
{
    const Setter setter{};

    setter(node, 7U);
}

void functor_pointer(Node* node)
{
    const Setter setter{};

    setter(*node, 7U);
}

void callback_reference(Node& node, const std::function<void(Node&, std::uint32_t)>& callback)
{
    callback(node, 8U);
}

void callback_pointer(Node* node, const std::function<void(Node*, std::uint32_t)>& callback)
{
    callback(node, 8U);
}
} // namespace corpus
