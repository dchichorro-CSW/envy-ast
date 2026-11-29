/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_lifetime_dead_code.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.8.1 (R341).
********************************************************************************
*/

// R341 (C++ 6.8.1) compliant: an object ended -- deleted, a union written through another
// member, a reference left on a temporary, the frame about to go -- and then reached only
// in code that never runs: a branch whose condition is false, a loop that never starts,
// the discarded statement of 'if constexpr' outside a template. A use no path reaches
// reaches nothing. Rule 0.0.1 reports the code no path reaches, and Rule 0.0.2 the
// conditions that never change.
#include <algorithm>
#include <cstdint>
#include <string>

namespace corpus
{
    struct Gauge
    {
        std::int32_t reading = 0;
    };

    union Number //@ R407
    {
        std::int32_t integer;
        float        real;
    };

    constexpr bool kTrace = false;

    void sink(std::int32_t value);

    void sink_real(float value);

    void deleted_then_read_under_false(Gauge* gauge)
    {
        delete gauge; //@ R456

        if (false) //@ R301
        {
            sink(gauge->reading); //@ R300
        }
    }

    void deleted_then_read_in_a_loop_that_never_starts(Gauge* gauge)
    {
        delete gauge; //@ R456

        while (false) //@ R301
        {
            sink(gauge->reading); //@ R300
        }
    }

    void deleted_then_read_in_a_discarded_statement(Gauge* gauge)
    {
        delete gauge; //@ R456

        if constexpr (kTrace)
        {
            sink(gauge->reading);
        }
    }

    void union_read_under_false()
    {
        Number number;

        number.integer = 1;

        if (false) //@ R301
        {
            sink_real(number.real); //@ R300
        }
    }

    void union_read_in_a_discarded_statement()
    {
        Number number;

        number.integer = 1;

        if constexpr (kTrace)
        {
            sink_real(number.real);
        }
    }

    void dangling_reference_read_in_a_discarded_statement()
    {
        const std::int32_t& larger = std::max(1, 2);

        if constexpr (kTrace)
        {
            sink(larger);
        }
    }

    const char* storage_returned_in_a_discarded_statement()
    {
        std::string text = "abc";

        if constexpr (kTrace)
        {
            return text.c_str();
        }

        return "kept";
    }
} // namespace corpus
