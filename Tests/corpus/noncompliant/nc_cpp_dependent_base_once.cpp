/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_dependent_base_once.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.4.3 (R336).
********************************************************************************
*/

/*
 * R336 non-compliant — MISRA C++:2023 Rule 6.4.3, how many findings one written name
 * makes. Three specializations of Front reach the one 'g()' in its body, and each finds
 * the base's g: the message names the base as the template writes it, never the
 * specialization, so the three are one finding. Two names one project macro writes
 * land at one place, and each is a finding of its own. Pair has two dependent bases
 * declaring 'h', and is a finding for each. The function-like macro is Rule 19.0.2's.
 */
#include <cstdint>

namespace corpus
{
inline void g()
{
}

inline void first()
{
}

inline void second()
{
}

inline void h()
{
}

template <typename T>
struct Hooks
{
    void g() const;
    void first() const;
    void second() const;
};

template <typename T>
struct Others
{
    void h() const;
};

template <typename T>
struct Left
{
    void h() const;
};

#define BOTH_STEPS() first(); second()   //@ R436

template <typename T>
struct Front : Hooks<T>
{
    void run() const
    {
        g();   //@ R336
    }

    void steps() const
    {
        BOTH_STEPS();   //@ R336 R336
    }
};

template <typename T>
struct Pair : Left<T>, Others<T>
{
    void run() const
    {
        h();   //@ R336 R336
    }
};

template struct Front<std::int8_t>;
template struct Front<std::int16_t>;
template struct Front<std::int32_t>;
template struct Pair<std::int32_t>;
} // namespace corpus
