/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_returned_local_readings.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 readings — MISRA C++:2023 Rule 6.8.2, returns that may hand the caller a pointer
 * or a reference to the function's own frame, and how each is read. Marked for this
 * rule since the user's answers of 2026-10-22:
 *
 *   - a conditional one of whose arms is a local and the other not -- a static, a
 *     parameter's referent, a null pointer: on the executions that choose the local the
 *     caller is handed it; until then neither rule reported it;
 *   - std::move of a local under an rvalue-reference return, which is defined to be the
 *     cast 'static_cast< T && >' this rule reports; Rule 6.8.1 reported it until then.
 *
 * Left unmarked for this rule:
 *
 *   - a structured binding by reference into a local, which reaches the local only
 *     through the reference the declaration makes, as the standard's own pointer
 *     variable reaches one only through its value; Rule 6.8.1 does not report it
 *     either;
 *   - a dynamic_cast of a local's address, which for a complete object yields a null
 *     pointer;
 *   - a reference return bound to a temporary converted from a local, which hands the
 *     caller the temporary rather than the local: Rule 6.8.1 reports it -- this rule did
 *     until 2026-10-22, naming the local.
 *
 * And one this rule reports, as it always has.
 */
#include <cstdint>
#include <utility>

namespace corpus
{
    struct Base
    {
        virtual ~Base() = default;

        std::int32_t value = 0;
    };

    struct Derived : Base
    {
        std::int32_t extra = 0;
    };

    struct Pair
    {
        std::int32_t first  = 0;
        std::int32_t second = 0;
    };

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

    std::int32_t&& a_local_moved()
    {
        std::int32_t local = 2;

        return std::move(local); //@ R342
    }

    std::int32_t& binding_by_reference_into_a_local()
    {
        Pair  local;
        auto& [first, second] = local;

        return first;
    }

    Derived* dynamic_cast_of_a_local()
    {
        Base local;

        return dynamic_cast<Derived*>(&local);
    }

    const std::int64_t& a_temporary_converted_from_a_local()
    {
        const std::int32_t local = 2;

        return local; //@ R341
    }

    std::int32_t& the_one_reported()
    {
        std::int32_t local = 2;

        return local; //@ R342
    }
} // namespace corpus
