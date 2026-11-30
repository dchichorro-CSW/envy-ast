/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_unnecessary_write_halts.cpp
* Description: Compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 compliant — MISRA C++:2023 Rule 0.1.1 and a path that stops the program without
 * unwinding it. A call to exit, _Exit, quick_exit, abort or terminate, or to a function
 * declared noexcept that does not return, ends the program where it stands: the object
 * is never destroyed and never written again, so a value written before it is, by the
 * letter, neither unobserved at the end of its life nor overwritten unread -- as a value
 * kept by a loop nothing leaves is not. A function that does not return and may throw
 * does unwind, and a write before it is reported (nc_cpp_unnecessary_write_unobserved).
 */
#include <cstdint>
#include <cstdlib>
#include <exception>

namespace corpus
{
std::int32_t produce(std::int32_t seed);
void consume(std::int32_t value);
[[noreturn]] void reset_processor() noexcept;

void before_reset()
{
    std::int32_t state = produce(0);
    consume(state);
    state = 7;
    reset_processor();
}

void before_quick_end()
{
    std::int32_t state = produce(0);
    consume(state);
    state = 7;
    std::_Exit(1); //@ R434
}

std::int32_t before_exit(bool failed)
{
    std::int32_t code = produce(0);

    if (failed)
    {
        code = 2;
        std::exit(1); //@ R434
    }

    return code;
}

std::int32_t before_abort(bool failed)
{
    std::int32_t code = produce(0);

    if (failed)
    {
        code = 2;
        std::abort(); //@ R434
    }

    return code;
}

std::int32_t before_terminate(bool failed)
{
    std::int32_t code = produce(0);

    if (failed)
    {
        code = 3;
        std::terminate(); //@ R434
    }

    return code;
}

void before_quick_exit()
{
    std::int32_t state = produce(0);
    consume(state);
    state = 9;
    std::quick_exit(1); //@ R434
}
} // namespace corpus
