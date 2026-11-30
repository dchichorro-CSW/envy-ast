/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_declarations_basic.cpp
* Description: Compliant C++ case: declarations basic.
********************************************************************************
*/

/*
 * Compliant for the chapter 0 and 6 twins, and four false-positive guards.
 *
 *  - A result deliberately not wanted is cast to void, which is how Rule 0.1.2
 *    says so; a void function has no result to want.
 *  - A parameter that cannot be used is left unnamed, or carries
 *    [[maybe_unused]] — both are the rule's own way out of Rule 0.2.2.
 *  - **A constructor parameter used only in the member initializer list is
 *    used.** The opposite was one of the two wrong findings
 *    a C detector produced on C++ code, because the initializer list is not part
 *    of the body; this file is the guard against it coming back.
 *  - Plain char is not one of the numerical types Rule 6.9.2 names, and neither
 *    is bool, so neither may be reported.
 *
 * Note what is *absent*: there is no global array here, and there cannot be. Rule
 * 6.0.2 wants an array with external linkage to state its size, but Rules 6.7.2
 * and 11.3.1 between them forbid the global and the array type, so under the whole
 * set the compliant form of such a declaration is not to have one.
 */
#include <cstdint>

namespace corpus
{
class Sensor
{
public:
    explicit Sensor(std::int32_t identifier, std::int32_t initial)
        : id(identifier), reading(initial)
    {
    }

    std::int32_t value() const
    {
        return reading;
    }

    void on_event(std::int32_t)
    {
    }

    void on_tick([[maybe_unused]] std::int32_t ticks)
    {
    }

private:
    std::int32_t id;
    std::int32_t reading;
};

std::int32_t produce();

void discard_deliberately()
{
    static_cast<void>(produce());
}

void returns_nothing()
{
}

char first_letter(const char* text)
{
    return (text == nullptr) ? '\0' : text[0];
}

bool is_ready(bool flag)
{
    return flag;
}

std::int32_t total()
{
    Sensor sensor{ 1, 2 };
    sensor.on_event(3);
    sensor.on_tick(4);
    returns_nothing();
    discard_deliberately();

    return sensor.value();
}

} // namespace corpus