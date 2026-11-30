/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_global_namespace_visibility.cpp
* Description: Compliant C++ case: global namespace visibility.
********************************************************************************
*/

/*
 * A permanent must-not-flag case for R328 (MISRA C++:2023 Rule 6.0.3), covering
 * the two clauses of its amplification — a using-directive and an inline
 * namespace — and the using-declaration form of its main sentence, in every
 * position where each is permitted.
 *
 * The rule names the global namespace and nothing else, so the same construct
 * one scope down is compliant; and its note 2 permits an anonymous namespace
 * outright, because its names have no external linkage however global they
 * look. Writing inline in front of an unnamed namespace changes neither of
 * those things, so the unnamed-inline namespace below must stay silent too. A
 * namespace alias is exempt by name.
 *
 * There is no plain anonymous namespace here as well as the inline one: a scope
 * holds one unnamed namespace, so writing both is ill-formed, and the plain
 * form is a must-not-flag neighbour in the non-compliant fixture instead.
 *
 * Nothing in this file breaches any rule.
 */
#include <cstdint>

namespace corpus
{
void handle(std::int32_t value);

namespace inner
{
void nested(std::int32_t value);
}

inline namespace version_1
{
void versioned(std::int32_t value);
}

using namespace inner;

namespace inner_alias = inner;

void calls_them()
{
    using namespace ::corpus::inner;

    handle(1);
    nested(2);
    versioned(3);
}
}

inline namespace
{
void inline_and_unnamed(std::int32_t value)
{
    static_cast<void>(value);
}
}

namespace shorthand = corpus::inner;

extern "C" void with_c_linkage();

namespace corpus
{
void reaches_the_rest()
{
    inline_and_unnamed(1);
    with_c_linkage();

    shorthand::nested(3);
}
}

/*
 * A using-declaration is forbidden in the global namespace and permitted
 * everywhere else, so these are the three positions that must stay silent: one
 * scope down, in a block, and in a class. The class form is a different
 * construct wearing the same syntax — an inheriting constructor — and it is
 * here because a detector that asked only "is this a UsingDecl" would report it.
 */
namespace elsewhere
{
using corpus::handle;

struct Base
{
    explicit Base(std::int32_t value);

protected:
    ~Base() = default;      // a non-polymorphic base is not deleted through a pointer
};

struct Derived : Base
{
    using Base::Base;
};

void in_a_block()
{
    using corpus::inner::nested;

    nested(1);
    handle(2);
}
}
