/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_returned_local_partial_select_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 compliant — MISRA C++:2023 Rule 6.8.2, conditionals no arm of which is an object of
 * the function's own frame, beside the ones it reports when some arm is: two statics, a
 * static and a reference parameter, a null pointer and a heap allocation, the caller's
 * pointer and a static, a local pointer variable's value, a local reference bound to the
 * caller's object, 'this', two locals returned by value, a returned lambda's init-captures
 * over statics, by reference, and over a local's value, by copy, and a local in the arm a
 * constant condition never chooses -- no execution hands it back.
 */
#include <cstdint>
#include <memory>

namespace corpus
{
    std::int32_t g_value = 0; //@ R340

    const std::int32_t* two_statics(bool first)
    {
        static const std::int32_t one = 1;
        static const std::int32_t two = 2;

        return first ? &one : &two;
    }

    const std::int32_t& a_static_or_the_callers(bool first, const std::int32_t& given)
    {
        return first ? g_value : given;
    }

    std::int32_t* null_or_the_heap(bool first)
    {
        return first ? nullptr : std::make_unique<std::int32_t>(1).release();
    }

    std::int32_t* the_callers_pointer_or_a_static(bool first, std::int32_t* given)
    {
        return first ? given : &g_value;
    }

    std::int32_t* a_pointer_variables_value(bool first, std::int32_t* given)
    {
        std::int32_t* held = given;

        return first ? held : nullptr;
    }

    std::int32_t& a_local_reference_to_the_callers(bool first, std::int32_t& given)
    {
        std::int32_t& alias = given;

        return first ? alias : g_value;
    }

    struct Node
    {
        std::int32_t value = 0;

        const Node* self_or_null(bool first) const
        {
            return first ? this : nullptr;
        }
    };

    std::int32_t two_locals_by_value(bool first)
    {
        const std::int32_t one = 1;
        const std::int32_t two = 2;

        return first ? one : two;
    }

    auto statics_captured_by_reference(bool first)
    {
        static std::int32_t one = 1; //@ R339
        static std::int32_t two = 2; //@ R339

        return [&value = first ? one : two]() { return value; };
    }

    auto a_locals_value_captured_by_copy(bool first)
    {
        const std::int32_t local = 2;

        return [value = first ? local : g_value]() { return value; };
    }

    constexpr bool kShared = true;

    std::int32_t& a_constant_condition_that_never_chooses_the_local()
    {
        std::int32_t local = 2;

        return kShared ? g_value : local; //@ R301
    }

    std::int32_t* a_size_test_that_never_holds()
    {
        std::int32_t local = 2;

        return (sizeof(std::int32_t) > 8U) ? &local : nullptr; //@ R301
    }
} // namespace corpus
