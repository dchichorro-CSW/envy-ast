/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_braced_bindings.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 through a braced initializer that only
 * reads the object: a reference to const bound with braces, a local or a member, and the
 * object copied into a member of an aggregate, so the parameter's target could be const.
 * Since 2026-10-18 a reference bound with braces is read as the reference declared, and an
 * element copied in as the copy the compiler makes of it; until then the pointer halves
 * were not reported, the walk taking the braced list for a place the object was handed on,
 * and the batch's first cut lost the copied reference half too. Each function taking a
 * reference stands beside its twin taking a pointer, and both are reported.
 */
#include <cstdint>

namespace corpus
{
struct Node
{
    std::uint32_t value;
};

struct Pair
{
    Node          node;
    std::uint32_t weight;
};

std::uint32_t local_reference(Node& node)                                    //@ R392
{
    const Node& alias{ node };

    return alias.value;
}

std::uint32_t local_pointer(Node* node)                                      //@ R392
{
    const Node& alias{ *node };

    return alias.value;
}

std::uint32_t copied_reference(Node& node)                                   //@ R392
{
    const Pair pair{ node, 1U };

    return pair.node.value + pair.weight;
}

std::uint32_t copied_pointer(Node* node)                                     //@ R392
{
    const Pair pair{ *node, 1U };

    return pair.node.value + pair.weight;
}

class Watcher
{
public:
    explicit Watcher(Node& node) : node_{ node }                             //@ R392
    {
    }

    std::uint32_t value() const
    {
        return node_.value;
    }

private:
    const Node& node_;
};

class PointerWatcher
{
public:
    explicit PointerWatcher(Node* node) : node_{ *node }                     //@ R392
    {
    }

    std::uint32_t value() const
    {
        return node_.value;
    }

private:
    const Node& node_;
};
} // namespace corpus
