/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_exception_safety.cpp
* Description: Non-compliant C++ case: exception safety.
********************************************************************************
*/

/*
 * R319 / R431 / R432 / R458 non-compliant — MISRA C++:2023 Rules 5.13.1, 18.3.3,
 * 18.4.1 and 21.6.4. An escape sequence the language does not define; a
 * function-try-block handler on a constructor and on a destructor reaching for a
 * member that no longer exists; a destructor, a move constructor, a move
 * assignment operator and a swap that are not noexcept; and a global operator
 * delete defined in one form only.
 */
#include <cstddef>
#include <cstdint>

namespace corpus
{
const char* undefined_escape()
{
    return "column\qvalue";                 //@ R319
}

class Throwing
{
public:
    Throwing() try : held(0)
    {
    }
    catch (...)
    {
        held = -1;                          //@ R431
    }

    ~Throwing() noexcept(false) try         //@ R432
    {
    }
    catch (...)
    {
        held = 0;                           //@ R431
    }

    Throwing(Throwing&& other)              //@ R416 R432
    {
        held = other.held;
    }

    // Three departures at once: not noexcept (both rules), and no lvalue-ref-
    // qualifier, which lets it be called on a temporary.
    Throwing& operator=(Throwing&& other)   //@ R344 R416 R416 R432
    {
        held = other.held;
        return *this;
    }

    void swap(Throwing& other)              //@ R432
    {
        const std::int32_t spare = held;
        held                     = other.held;
        other.held               = spare;
    }

private:
    std::int32_t held;                      //@ R420
};
} // namespace corpus

// A replacement operator delete has to be at global scope, so Rule 6.0.3
// reports it as well — the two rules genuinely pull in opposite directions
// here, and the report is faithful to both.
void operator delete(void* p, std::size_t size) noexcept;   //@ R458 R328
