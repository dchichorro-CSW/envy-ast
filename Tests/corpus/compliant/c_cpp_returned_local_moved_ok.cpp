/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_returned_local_moved_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.2 (R342).
********************************************************************************
*/

/*
 * R342 compliant — MISRA C++:2023 Rule 6.8.2, std::move and std::forward returned where
 * what they hand on is not an object of the function's own frame: a parameter of
 * rvalue-reference type, a reference parameter, a forwarding reference in each of its
 * instantiations, a local reference bound to the caller's object, a member reached through
 * 'this', '*this' itself, a static, and a local moved out by value -- the ordinary move
 * into the return value. And a call of the project's that is handed a local and returns a
 * reference: not the two calls the standard defines as a cast.
 */
#include <cstdint>
#include <utility>

namespace corpus
{
    std::int32_t g_value = 0; //@ R340

    std::int32_t&& an_rvalue_reference_parameter(std::int32_t&& given)
    {
        return std::move(given);
    }

    std::int32_t&& a_reference_parameter(std::int32_t& given)
    {
        return std::move(given); //@ R475
    }

    template <class T> T&& forwarded(T&& given)
    {
        return std::forward<T>(given);
    }

    std::int32_t& forwarded_both_ways(std::int32_t&& temporary)
    {
        std::int32_t&& moved = forwarded(std::move(temporary));

        static_cast<void>(moved);

        return forwarded(g_value);
    }

    std::int32_t&& a_local_reference_to_the_callers(std::int32_t& given)
    {
        std::int32_t& alias = given;

        return std::move(alias);
    }

    struct Holder
    {
        std::int32_t value = 0;

        std::int32_t&& member_through_this() &&
        {
            return std::move(this->value);
        }

        Holder&& itself() &&
        {
            return std::move(*this);
        }
    };

    std::int32_t&& a_static()
    {
        return std::move(g_value);
    }

    std::int32_t a_local_moved_out_by_value()
    {
        std::int32_t local = 2;

        return std::move(local);
    }

    std::int32_t& pick(std::int32_t& one);

    std::int32_t& a_call_of_the_projects()
    {
        std::int32_t local = 2;

        return pick(local);
    }
} // namespace corpus
