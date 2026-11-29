/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_shared_library_buffer.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 25.5.3 (R470).
********************************************************************************
*/

/* R470 (25.5.3): a pointer into the library's own storage, used after a second
   call that may have rewritten it.

   These eight functions return a pointer to an object inside the implementation,
   and the implementation is entitled to serve every call from one static buffer —
   so a later call silently overwrites what an earlier one returned, and the
   earlier pointer then addresses somebody else's answer. Mandatory in both
   standards, which state it in the same words: the same three groupings, and the
   same one-way relation between setlocale and localeconv.

   Undecidable in general, because which calls have run by the time a pointer is
   read depends on the path taken. What is settled here is the straight-line case,
   which is the shape the defect actually takes — and the shape of the standard's
   own example. */
#include <clocale>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>

namespace corpus
{
    void consume(const char* text);
    void consume_time(const std::tm* when);
    void consume_lconv(const std::lconv* data);

    void two_messages(std::int32_t first_code, std::int32_t second_code)
    {
        const char* message = std::strerror(first_code); //@ R452

        consume(message);
        consume(std::strerror(second_code)); //@ R452
        consume(message); //@ R470
    }

    void two_locales()
    {
        const char* previous = std::setlocale(LC_ALL, nullptr); //@ R468

        static_cast<void>(std::setlocale(LC_NUMERIC, "C")); //@ R468
        consume(previous); //@ R470
    }

    // asctime and ctime share a buffer, and so do gmtime and localtime.
    void a_local_time_and_a_utc_one(const std::time_t* first, const std::time_t* second)
    {
        const std::tm* early = std::localtime(first);
        const std::tm* late  = std::gmtime(second);

        consume_time(early); //@ R470
        consume_time(late);
    }

    // The amplification's fourth clause, which is not a group: setlocale may change
    // the very locale data localeconv handed back a pointer into. This is the
    // standard's own example for the rule.
    void locale_data_then_a_locale_change()
    {
        const std::lconv* data = std::localeconv();

        static_cast<void>(std::setlocale(LC_MONETARY, "C")); //@ R468
        consume_lconv(data); //@ R470
    }

    // And the other way round, which the standard does not say: nothing suggests
    // localeconv disturbs what setlocale returned.
    void a_locale_change_then_locale_data()
    {
        const char* previous = std::setlocale(LC_ALL, nullptr); //@ R468

        static_cast<void>(std::localeconv());
        consume(previous);
    }

    // Compliant — a copy taken before the second call survives it, which is the
    // compliant half of the standard's own example.
    void a_copy_taken_first(std::int32_t first_code, std::int32_t second_code)
    {
        const std::string copy{ std::strerror(first_code) }; //@ R452

        consume(std::strerror(second_code)); //@ R452
        consume(copy.c_str());
    }
} // namespace corpus
