/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_shared_library_buffer.cpp
* Description: Compliant case for MISRA C++:2023 Rule 25.5.3 (R470).
********************************************************************************
*/

/* R470 (25.5.3) compliant: no pointer into the library's own storage outlives a
   call that could have rewritten it.

   Two ways of getting there, and the standard's example uses both. Copy the
   result before anything else runs, so what is read afterwards is the program's
   own storage; or fetch it again each time, so the pointer in hand is always the
   most recent answer.

   Note what the rule does *not* say. It pairs asctime with ctime and gmtime with
   localtime because those may share a buffer, and it makes setlocale invalidate a
   localeconv result — but only in that direction. localtime and getenv are
   unrelated, and calling one says nothing about the other's answer. */
#include <clocale>
#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <string>

namespace corpus
{
    void consume(const char* text);
    void consume_time(const std::tm* when);

    // Copy first: what is read afterwards is the program's own storage. (getenv
    // rather than strerror, which Rule 25.5.1 bans outright — the copy-first idiom
    // is the same whichever of the eight functions produced the pointer.)
    void copies_before_the_second_call(const char* first_name, const char* second_name)
    {
        const std::string first{ std::getenv(first_name) };

        consume(std::getenv(second_name));
        consume(first.c_str());
    }

    // Or fetch again: the pointer in hand is always the most recent answer.
    void refetches_each_time(const char* first_name, const char* second_name)
    {
        consume(std::getenv(first_name));
        consume(std::getenv(second_name));
        consume(std::getenv(first_name));
    }

    // Two functions that do not share a buffer say nothing about each other.
    void unrelated_functions(const std::time_t* when, const char* name)
    {
        const std::tm* moment = std::localtime(when);

        consume(std::getenv(name));
        consume_time(moment);
    }

    // A fresh result replaces a stale one, so the use that follows is of the new one.
    void reassigned_before_use(const std::time_t* first, const std::time_t* second)
    {
        const std::tm* moment = std::localtime(first);

        consume_time(moment);

        moment = std::gmtime(second);

        consume_time(moment);
    }
} // namespace corpus
