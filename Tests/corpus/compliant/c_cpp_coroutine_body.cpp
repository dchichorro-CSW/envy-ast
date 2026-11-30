/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_coroutine_body.cpp
* Description: Compliant C++ case: coroutine body.
********************************************************************************
*/

//@std c++20
/*
 * Compliant — coroutines whose written bodies do nothing the rules that read a body
 * report: parameters read, one of class type by value across a suspension, a reference
 * written through, a local written before it is read, a moved-from object given a value
 * again, and a call that is not to itself. Since 2026-10-18 each body is asked what it
 * does. And none of the ways a coroutine leaves is a finding: a co_return with a value
 * through return_value, a generator and a task that run off the end, which return_void
 * defines — Rules 9.6.5 and 9.6.4 read how a C++17 function leaves, and are not asked of
 * a coroutine.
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

struct Value
{
    struct promise_type
    {
        Value get_return_object()
        {
            return Value{};
        }
        std::suspend_never initial_suspend() noexcept
        {
            return {};
        }
        std::suspend_never final_suspend() noexcept
        {
            return {};
        }
        void return_value(std::int32_t result) noexcept
        {
            static_cast<void>(result);
        }
        void unhandled_exception() noexcept
        {
        }
    };
};

struct Generator
{
    struct promise_type
    {
        Generator get_return_object()
        {
            return Generator{};
        }
        std::suspend_always initial_suspend() noexcept
        {
            return {};
        }
        std::suspend_always final_suspend() noexcept
        {
            return {};
        }
        std::suspend_always yield_value(std::int32_t item) noexcept
        {
            static_cast<void>(item);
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

std::int32_t step(std::int32_t value);

Task calls_another(std::int32_t value)
{
    static_cast<void>(step(value));
    co_return;
}

Task by_value_across_a_suspension(std::string text)
{
    std::size_t size = text.size();
    static_cast<void>(size);
    co_await std::suspend_always{};
    size = text.size();
    static_cast<void>(size);
}

Task written_through(std::int32_t& value)
{
    value = 1;
    co_return;
}

Task written_first()
{
    std::int32_t result = 0;
    result = 2;
    std::int32_t copy = result;
    static_cast<void>(copy);
    co_return;
}

Task given_a_value_again(std::string text)
{
    std::string taken = std::move(text);
    text = "again";
    std::size_t size = text.size() + taken.size();
    static_cast<void>(size);
    co_return;
}

Value returns_a_value(std::int32_t value)
{
    co_await std::suspend_always{};
    co_return value + 1;
}

Generator yields(std::int32_t limit)
{
    std::int32_t index = 0;
    while (index < limit)
    {
        co_yield index;
        ++index;
    }
}

Task runs_off_the_end(std::int32_t value)
{
    std::int32_t kept = value;
    static_cast<void>(kept);
    co_await std::suspend_always{};
}
} // namespace corpus
