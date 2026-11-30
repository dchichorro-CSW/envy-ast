/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_exception_safety.cpp
* Description: Compliant C++ case: exception safety.
********************************************************************************
*/

/*
 * R319 / R431 / R432 / R458 compliant. Only escapes the language defines; a
 * function-try-block handler that touches nothing belonging to the object; a
 * destructor, move operations and a swap that are all noexcept; and both forms of
 * the global operator delete, or neither — here, neither.
 *
 * The guard that matters for Rule 5.13.1 is the raw string literal: a backslash
 * inside one is an ordinary character, not an escape, so nothing in it may be
 * reported.
 */
#include <cstdint>

namespace corpus
{
const char* defined_escapes()
{
    return "tab\there\nnewline\backslash\x41\u00e9";
}

const char* raw_backslashes()
{
    return R"(C:\temp\q)";
}

class Safe
{
public:
    Safe() try : held(0)
    {
    }
    catch (...)
    {
        // Nothing here touches the object: it does not exist yet.
    }

    // Customized, not defaulted: Rule 15.0.1 obliges a class that writes its own
    // move operations to write its own destructor too, since whatever the move is
    // looking after has to be released as well.
    ~Safe()
    {
        held = 0;
    }

    Safe(Safe&& other) noexcept : held(other.held)
    {
    }

    Safe& operator=(Safe&& other) & noexcept
    {
        held = other.held;
        return *this;
    }

    void swap(Safe& other) noexcept
    {
        const std::int32_t spare = held;
        held                     = other.held;
        other.held               = spare;
    }

    std::int32_t value() const
    {
        return held;
    }

private:
    std::int32_t held;
};
} // namespace corpus
