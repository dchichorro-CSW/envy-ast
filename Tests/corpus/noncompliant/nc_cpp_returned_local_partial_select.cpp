/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local_partial_select.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 non-compliant — MISRA C++:2023 Rule 6.8.2, a conditional SOME arm of which hands the
 * caller a pointer or a reference to the function's own frame: the other arm a static, the
 * caller's object, a null pointer, a heap allocation or a pointer parameter, nested, thrown,
 * through std::addressof and a dereference, two locals beside a static, a returned lambda's
 * init-capture over such a conditional, by reference and by copy, a constant condition that
 * chooses the local, and a function template's instantiation whose constant condition does
 * (the other instantiation is not reported). On the executions that choose the frame's arm
 * the caller receives storage that is destroyed as the function returns (until then only a
 * conditional every arm of which was the frame's was reported).
 */
#include <cstdint>
#include <memory>

namespace corpus
{
    std::int32_t g_value = 0; //@ R340

    const std::int32_t& a_local_or_a_static(bool first)
    {
        static const std::int32_t fixed = 1;
        const std::int32_t        local = 2;

        return first ? local : fixed; //@ R342
    }

    const std::int32_t& a_local_or_the_callers(bool first, const std::int32_t& given)
    {
        const std::int32_t local = 2;

        return first ? local : given; //@ R342
    }

    std::int32_t* a_local_or_null(bool first)
    {
        std::int32_t local = 2;

        return first ? &local : nullptr; //@ R342
    }

    std::int32_t* the_heap_or_a_local(bool first)
    {
        std::int32_t local = 2;

        return first ? std::make_unique<std::int32_t>(3).release() : &local; //@ R342
    }

    std::int32_t* the_callers_pointer_or_a_local(bool first, std::int32_t* given)
    {
        std::int32_t local = 2;

        return first ? given : &local; //@ R342
    }

    std::int32_t* nested(bool first, bool second)
    {
        std::int32_t local = 2;

        return first ? (second ? &local : &g_value) : nullptr; //@ R342
    }

    void thrown(bool first)
    {
        std::int32_t local = 2;

        throw first ? &local : nullptr; //@ R342 R427
    }

    std::int32_t* through_addressof(bool first)
    {
        std::int32_t local = 2;

        return std::addressof(first ? local : g_value); //@ R342
    }

    std::int32_t& through_a_dereference(bool first, std::int32_t* given)
    {
        std::int32_t local = 2;

        return *(first ? &local : given); //@ R342
    }

    std::int32_t* two_locals_and_a_static(std::int32_t which)
    {
        std::int32_t one = 1;
        std::int32_t two = 2;

        return (which == 1) ? &one : ((which == 2) ? &two : &g_value); //@ R342
    }

    auto captured_by_reference(bool first)
    {
        static std::int32_t fixed = 1; //@ R339
        std::int32_t        local = 2;

        return [&value = first ? local : fixed]() { return value; }; //@ R342
    }

    auto captured_as_an_address(bool first)
    {
        std::int32_t local = 2;

        return [where = first ? &local : nullptr]() { return where != nullptr; }; //@ R342
    }

    constexpr bool kShared = false;

    std::int32_t& a_constant_condition_that_chooses_the_local()
    {
        std::int32_t local = 2;

        return kShared ? g_value : local; //@ R342 R301
    }

    template <class T> const T& chosen_by_size()
    {
        static const T fixed{};
        const T        local{};

        return (sizeof(T) > 4U) ? local : fixed; //@ R342
    }

    std::int64_t both_sizes()
    {
        return chosen_by_size<std::int64_t>() + chosen_by_size<std::int32_t>();
    }
} // namespace corpus
