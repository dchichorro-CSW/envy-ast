/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_coroutine_body.cpp
* Description: Non-compliant C++ case: coroutine body.
********************************************************************************
*/

//@std c++20
/*
 * Non-compliant — what a coroutine's written body does, asked of it as of any other
 * body. A coroutine's body is a CoroutineBodyStmt, and until 2026-10-18 VisitFunctionDecl
 * left before any check that reads a body for it, so each coroutine below was reported by
 * nothing where the same statements in a function were reported by the rule its marker
 * names — MISRA C++ Rule 8.2.10 for a call to itself, 0.2.2 for a parameter nothing reads,
 * 10.1.1 for a reference nothing writes through, 0.0.1 for code after a co_return, 11.6.2
 * for a read before any write, and 28.6.3 for a moved-from object read and a caller's
 * object left moved from.
 */
#include <coroutine>
#include <cstdint>
#include <string>
#include <utility>

namespace corpus
{
struct Task
{
    struct promise_type
    {
        Task get_return_object()
        {
            return Task{};
        }
        std::suspend_never initial_suspend() noexcept
        {
            return {};
        }
        std::suspend_never final_suspend() noexcept
        {
            return {};
        }
        void return_void() noexcept
        {
        }
        void unhandled_exception() noexcept
        {
        }
    };
};

Task calls_itself(std::int32_t value) //@ R368
{
    if (value > 0)
    {
        static_cast<void>(calls_itself(value - 1));
    }
    co_return;
}

Task unread_parameter(std::int32_t value, std::int32_t unused) //@ R305
{
    std::int32_t kept = value;
    static_cast<void>(kept);
    co_return;
}

Task read_only_reference(std::int32_t& value) //@ R392
{
    std::int32_t kept = value + 1;
    static_cast<void>(kept);
    co_return;
}

Task after_co_return(std::int32_t value)
{
    co_return;
    value = 2; //@ R300
}

Task read_before_write()
{
    std::int32_t result; //@ R401
    std::int32_t copy = result; //@ R402
    static_cast<void>(copy);
    co_return;
}

Task moved_then_read(std::string text)
{
    std::string taken = std::move(text);
    std::size_t size = text.size() + taken.size(); //@ R475
    static_cast<void>(size);
    co_return;
}

Task caller_left_moved(std::string& text)
{
    std::string taken = std::move(text); //@ R475
    co_return;
}
} // namespace corpus
