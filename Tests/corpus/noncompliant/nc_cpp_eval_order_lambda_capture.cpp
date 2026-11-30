/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_eval_order_lambda_capture.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 4.6.1 (R313).
********************************************************************************
*/

/*
 * R313 non-compliant — MISRA C++:2023 Rule 4.6.1 and what a lambda does where it is
 * written. Its captures are initialized there: a copy reads the object, and an
 * init-capture's initializer is evaluated, so either is unsequenced against a
 * modification in another argument of the same call. A capture default copies too,
 * and the read is the default's, at the '=', not the body's use that made it — the
 * body is on the next line here, so a detector reading the body instead would put
 * its finding a line too low. And the body is still judged, statement by statement,
 * as any other full expression is.
 */
#include <cstdint>

namespace corpus
{
template <typename F>
std::int32_t call(F function, std::int32_t value)
{
    return function(value);
}

std::int32_t copy_capture(std::int32_t x)
{
    std::int32_t r = 0;

    r = call([x](std::int32_t v) { return v + x; }, x++); //@ R313 R302

    return r + x;
}

std::int32_t init_capture(std::int32_t x)
{
    std::int32_t r = 0;

    r = call([y = x](std::int32_t v) { return v + y; }, x++); //@ R313 R302

    return r + x;
}

std::int32_t capture_default(std::int32_t x)
{
    std::int32_t r = 0;

    r = call([=](std::int32_t v) //@ R313 R302
             { return v + x; },
             x++);

    return r + x;
}

std::int32_t body_statement(std::int32_t x)
{
    return call([](std::int32_t v) { std::int32_t t = v; return t++ + t; }, x); //@ R313
}
} // namespace corpus
