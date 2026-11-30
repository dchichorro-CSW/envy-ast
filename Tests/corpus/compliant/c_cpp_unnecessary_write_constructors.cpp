/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_constructors.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1 and what constructors do. A class whose
 * constructor -- or the constructor of a member, or a default member initializer -- can
 * hand the object's address to someone else is not tracked: the value written may be read
 * through that address. And a constructor's initializers read its parameters before the
 * body runs, so a parameter one of them names is let go, whether the initializer is a
 * member's, a base's or a delegation. A constructor template is asked through each of its
 * specializations: one that hands `this` on publishes the object built through it, as a
 * member built in place inside a braced list and an intrusive node linking itself into
 * a list do. A base whose constructor publishes the object, a
 * constructor that writes nothing and an assignment defaulted but not trivial are in
 * nc_cpp_unnecessary_write_not_tracked.cpp, beside the findings of the rules they break.
 */
#include <cstdint>

namespace corpus
{
struct Node;
struct Enrolled;
struct Waiter;
extern Node*         g_last_node;
extern std::int32_t* g_watched;
void notify();
void enrol(Enrolled* enrolled);
std::int32_t produce(std::int32_t seed);
void consume(std::int32_t value);

struct Node
{
    std::int32_t value;

    Node() : value(0)
    {
        g_last_node = this;
    }
};

struct Wrapper
{
    Node         node;
    std::int32_t extra = 0;
};

void member_publishes()
{
    Wrapper wrapper;
    wrapper.node.value = 5;
    notify();
    wrapper.node.value = 6;
    notify();
}

struct Watched
{
    std::int32_t value;

    Watched() : value(0)
    {
        g_watched = &value;
    }
};

void member_address_published()
{
    Watched watched;
    watched.value = 1;
    notify();
    watched.value = 2;
    notify();
}

struct SelfAware
{
    const SelfAware* self = this;
    std::int32_t     value = 0;
};

std::int32_t default_member_publishes()
{
    SelfAware aware{};
    aware.value = 3;
    aware.value = 4;
    return aware.self->value;
}

struct Holder
{
    std::int32_t kept;
    std::int32_t count;

    explicit Holder(std::int32_t start) : kept(start), count(0)
    {
        start = produce(start);
        consume(start);
    }
};

struct Base
{
    std::int32_t base_value;

    explicit Base(std::int32_t start) : base_value(start)
    {
    }
};

struct FromBase : Base
{
    std::int32_t own;

    explicit FromBase(std::int32_t start) : Base(start), own(0)
    {
        start = 7;
        own   = start;
    }
};

struct Enrolled
{
    std::int32_t value;

    template <typename T>
    explicit Enrolled(T seed) : value(static_cast<std::int32_t>(seed))
    {
        enrol(this);
    }
};

std::int32_t through_constructor_template()
{
    Enrolled enrolled(5);
    enrolled.value = 1;
    notify();
    enrolled.value = 2;
    return enrolled.value;
}

struct Packed
{
    Enrolled     inner;
    std::int32_t count;
};

std::int32_t built_in_place()
{
    Packed packed{ Enrolled(5), 1 };
    packed.inner.value = 1;
    notify();
    packed.inner.value = 2;
    return packed.inner.value;
}

struct WaitList
{
    Waiter* head = nullptr;
};

struct Waiter
{
    Waiter*      next;
    std::int32_t ready;

    template <typename List>
    explicit Waiter(List& list) : next(list.head), ready(0)
    {
        list.head = this;
    }
};

void wake_all(WaitList& list);

std::int32_t intrusive_node(WaitList& list)
{
    Waiter waiter(list);
    waiter.ready = 0;
    wake_all(list);
    waiter.ready = 0;
    wake_all(list);
    return 0;
}

struct Delegating
{
    std::int32_t sum;

    Delegating(std::int32_t first, std::int32_t second) : sum(first + second)
    {
    }

    explicit Delegating(std::int32_t first) : Delegating(first, 1)
    {
        first = 3;
        sum += first;
    }
};
} // namespace corpus
