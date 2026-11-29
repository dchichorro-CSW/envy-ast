/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_param_bindings.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1, exception 2 and the modification clause
 * reached through C++'s bindings. A pointer handed to a parameter of type `T * const &` lands
 * in a pointer to non-const all the same -- the standard containers take their elements
 * that way -- and a braced list, a cast or a return can bind a reference to non-const to
 * the object. Each of these was reported, and adding the qualifier would not compile.
 */
#include <cstdint>
#include <vector>

namespace corpus
{
struct Node
{
    std::int32_t value;
};

template <typename T>
struct List
{
    T*           data;
    std::int32_t count;

    bool contains(const T& wanted) const
    {
        bool found = false;

        for (std::int32_t index = 0; index < count; ++index)
        {
            found = found || (data[index] == wanted);
        }

        return found;
    }
};

struct Holder
{
    std::int32_t& slot;
};

struct Base
{
    std::int32_t tag;
};

struct Derived : Base
{
    std::int32_t extra;
};

// push_back takes `Node * const &`: n is copied into the vector's pointer to non-const.
void enrol(std::vector<Node*>& all, Node* node)
{
    all.push_back(node);
}

// contains takes `const T &` with T a pointer to non-const.
bool listed(const List<Node*>& list, Node* node)
{
    return list.contains(node);
}

// A braced list binds the aggregate's reference member to the object.
void bind_slot(Node* node)
{
    Holder holder = { node->value };

    holder.slot = 5;
}

// The object cast to a reference to non-const, then written.
void tag_derived(Base* base)
{
    static_cast<Derived&>(*base).extra = 1;
}

// The object handed back as a reference to non-const: the caller may write it -- a member
// of it, or the whole of it.
std::int32_t& value_of(Node* node)
{
    return node->value;
}

std::int32_t& counter_of(std::int32_t* tally)
{
    return *tally;
}
} // namespace corpus
