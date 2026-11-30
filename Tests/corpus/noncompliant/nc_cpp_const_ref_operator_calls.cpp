/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_operator_calls.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 through a call of a lambda, a function
 * object or a std::function whose parameter is a reference or pointer to const: the
 * object is only read, so the parameter's target could be const. The arguments of such a
 * call are read one along from the parameters since 2026-10-18; these stay reported. Each
 * function taking a reference stands beside its twin taking a pointer.
 */
#include <cstdint>
#include <functional>

namespace corpus
{
struct Node
{
    std::uint32_t value;
};

struct Reader
{
    std::uint32_t operator()(const Node& node, std::uint32_t scale) const
    {
        return node.value * scale;
    }
};

std::uint32_t lambda_address(Node& node)                                     //@ R392
{
    const auto get = [](const Node* source, std::uint32_t scale) { return source->value * scale; };

    return get(&node, 2U);
}

std::uint32_t lambda_pointer(Node* node)                                     //@ R392
{
    const auto get = [](const Node* source, std::uint32_t scale) { return source->value * scale; };

    return get(node, 2U);
}

std::uint32_t peek_address(Node& node)                                       //@ R392
{
    const auto peek = [](const Node* source) { return source->value; };

    return peek(&node);
}

std::uint32_t peek_pointer(Node* node)                                       //@ R392
{
    const auto peek = [](const Node* source) { return source->value; };

    return peek(node);
}

std::uint32_t functor_reference(Node& node)                                  //@ R392
{
    const Reader reader{};

    return reader(node, 3U);
}

std::uint32_t functor_pointer(Node* node)                                    //@ R392
{
    const Reader reader{};

    return reader(*node, 3U);
}

std::uint32_t callback_reference(Node&                                                        node,  //@ R392
                                 const std::function<std::uint32_t(const Node&, std::uint32_t)>& callback)
{
    return callback(node, 4U);
}
} // namespace corpus
