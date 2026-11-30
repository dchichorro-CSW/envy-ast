/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_not_tracked.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1 beside objects it does not track, each
 * of which breaks a rule of its own and is marked for it: a volatile object, a static
 * one, a union, a constant used as an array bound, an array decaying into a call or
 * walked by a range-based for, an element written at an index nobody can name, a capture
 * by reference that a default implies, a base whose constructor publishes the object, a
 * constructor that writes nothing, an assignment defaulted but not trivial, and a
 * function that calls setjmp, whose longjmp may come back to read any local. None of
 * them is reported under this rule. The last function is one it does report, so that the
 * file is not silent for the wrong reason.
 */
#include <csetjmp> //@ R461
#include <cstdint>
#include <cstring>

namespace corpus
{
union Bits //@ R407
{
    std::uint32_t whole;
    float         real;
};

struct Registered
{
    std::int32_t value = 0;

    Registered()
    {
        watch(value);
    }

    static void watch(std::int32_t& value);
};

struct Derived : Registered //@ R415
{
    std::int32_t extra = 0;
};

struct Raw
{
    std::int32_t a; //@ R420

    Raw()
    {
    }
};

struct Empty
{
    std::int32_t v; //@ R420

    Empty()
    {
    }
};

struct Outer
{
    Empty inner;
};

struct Accumulator
{
    std::int32_t total;

    Accumulator& operator=(const Accumulator& other) //@ R344 R415 R416
    {
        total += other.total;
        return *this;
    }
};

struct Pair
{
    Accumulator first;
};

std::int32_t produce(std::int32_t seed);
void consume(std::int32_t value);
void notify();

void volatile_object()
{
    volatile std::int32_t level = 0; //@ R393
    level = 1;
    level = 2;
}

void static_object()
{
    static std::int32_t calls = 0; //@ R339
    calls = 1;
    calls = 2;
}

std::uint32_t union_object()
{
    Bits bits{};
    bits.whole = 1U;
    bits.whole = 2U;
    return bits.whole;
}

std::int32_t constant_as_bound()
{
    const std::int32_t count         = 4;
    std::int32_t       values[count] = {}; //@ R399
    return values[0];
}

std::int32_t array_decays()
{
    std::int32_t values[4] = {}; //@ R399
    values[0] = 1;
    static_cast<void>(std::memset(values, 0, sizeof(values))); //@ R354
    return values[0];
}

std::int32_t array_walked()
{
    std::int32_t values[3] = { 1, 2, 3 }; //@ R399
    std::int32_t sum       = 0;
    values[0] = 4;

    for (const std::int32_t value : values)
    {
        sum += value;
    }

    return sum;
}

std::int32_t unknown_then_known(std::int32_t at)
{
    std::int32_t values[4] = {}; //@ R399
    values[at] = 1;
    values[0]  = 2;
    return values[1];
}

std::int32_t captured_by_default()
{
    std::int32_t value = 0;
    auto read = [&]() { return value; }; //@ R358
    value = 3;
    return read();
}

void base_publishes()
{
    Derived derived;
    derived.value = 1;
    notify();
    derived.value = 2;
    notify();
}

std::int32_t constructor_writes_nothing(const Raw& from)
{
    Raw raw;
    raw = from;
    return raw.a;
}

std::int32_t member_constructor_writes_nothing(const Outer& from)
{
    Outer outer;
    outer = from;
    return outer.inner.v;
}

std::int32_t defaulted_not_trivial(const Pair& in)
{
    Pair pair{};
    pair = in;
    return pair.first.total;
}

std::jmp_buf g_resume; //@ R340 R399
void may_jump();

std::int32_t resumed_by_longjmp()
{
    std::int32_t state = 0;

    if (setjmp(g_resume) != 0) //@ R354 R461
    {
        return state;
    }

    state = 1;
    may_jump();
    state = 2;
    may_jump();
    return 0;
}

std::int32_t tracked_beside_them()
{
    std::int32_t value = produce(1);
    value = produce(2); //@ R302
    return value;
}
} // namespace corpus
