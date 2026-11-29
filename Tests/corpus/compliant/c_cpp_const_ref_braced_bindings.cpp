/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_braced_bindings.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1's second exception through a braced
 * initializer: the object is bound to a reference to non-const written with braces -- a
 * local, a member of an aggregate, a member in a constructor's initializer list, the
 * parameter of the constructor that converts it into a member -- and written through it.
 * Until 2026-10-18 a braced list ended the reference path's walk as a read, and every
 * reference half was reported while its pointer twin was not. Neither half of a pair is
 * reported for Rule 10.1.1. The converting constructor has to be one the compiler may
 * call implicitly, which Rule 15.1.3 (R419) reports; it is here because the conversion
 * is what the shape is about.
 */
#include <cstdint>

namespace corpus
{
struct Node
{
    std::uint32_t value;
};

struct NodeRef
{
    Node& node;
};

struct NodePtr
{
    Node* node;
};

class Toucher
{
public:
    Toucher(Node& node) : node_(node)                                        //@ R419
    {
    }

    void touch()
    {
        ++node_.value;
    }

private:
    Node& node_;
};

struct Job
{
    Toucher       toucher;
    std::uint32_t weight;
};

void local_reference(Node& node)
{
    Node& alias{ node };

    alias.value = 1U;
}

void local_pointer(Node* node)
{
    Node* alias{ node };

    alias->value = 1U;
}

void aggregate_reference(Node& node)
{
    const NodeRef holder{ node };

    holder.node.value = 2U;
}

void aggregate_pointer(Node* node)
{
    const NodePtr holder{ node };

    holder.node->value = 2U;
}

void converted_reference(Node& node)
{
    Job job{ node, 1U };

    job.toucher.touch();
}

void converted_pointer(Node* node)
{
    Job job{ *node, 1U };

    job.toucher.touch();
}

class Resetter
{
public:
    explicit Resetter(Node& node) : node_{ node }
    {
    }

    void reset()
    {
        node_.value = 0U;
    }

private:
    Node& node_;
};

class PointerResetter
{
public:
    explicit PointerResetter(Node* node) : node_{ node }
    {
    }

    void reset()
    {
        node_->value = 0U;
    }

private:
    Node* node_;
};
} // namespace corpus
