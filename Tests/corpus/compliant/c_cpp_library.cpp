/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_library.cpp
* Description: Compliant C++ case: library.
********************************************************************************
*/

/*
 * Compliant for chapter 21's twin set, and three false-positive guards that
 * matter more than the passing cases:
 *
 *  - <csignal> may be *included* without breaking Rule 21.10.3, which forbids the
 *    facilities rather than the header. C Rule 21.5 does forbid the header, so a
 *    C file writing the same include is reported and this one is not — the two
 *    rules genuinely differ and the tables say so.
 *  - signal( x, SIG_IGN) is the rule's own exception: it disables a signal
 *    rather than installing a handler.
 *  - a project function that happens to be called exit, printf or terminate is
 *    not the library's, and naming it must report nothing.
 */
#include <cstdint>
#include <csignal>

namespace corpus
{
namespace project
{
    std::int32_t exit(std::int32_t code)
    {
        return code;
    }

    std::int32_t printf(const char* text)
    {
        return (text == nullptr) ? 0 : 1;
    }

    void terminate()
    {
    }
} // namespace project

void silence_termination()
{
    // The result is deliberately unwanted, which Rule 0.1.2 says with a cast.
    static_cast<void>(std::signal(SIGTERM, SIG_IGN));
}

std::int32_t shut_down(std::int32_t code)
{
    project::terminate();
    return project::exit(code);
}

std::int32_t announce(const char* text)
{
    return project::printf(text);
}

} // namespace corpus