/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case c_cpp_limited_visibility.
********************************************************************************
*/

/* R304 (0.2.1) / R306 (0.2.3) compliant: every entity with limited visibility
   here is named at least once, and the one that is not is a guard the guideline
   excepts.

   The unnamed-namespace constant and the block-scope alias and tag are the three
   shapes the rules reach, and each is used. The fourth shape is the RAII guard —
   a variable of class type with a user-provided constructor or destructor, which
   the guideline counts as used because what it is declared for is what those two
   do. Every std::lock_guard in a program is written that way. */
#include "header.hpp"

namespace corpus
{
namespace
{
using Counter = std::int32_t;

/* Not a lock, but the same shape and with no library dependency: constructor and
   destructor both user-provided, and nothing names the object again. */
class Guard
{
public:
    explicit Guard(std::int32_t& counter) : held(counter)
    {
        held += 1;
    }

    ~Guard()
    {
        held -= 1;
    }

    Guard(const Guard& other) = delete;

    Guard& operator=(const Guard& other) & = delete;

private:
    std::int32_t& held;
};

struct Reading
{
    std::int32_t value;
};

const Counter step = 2;
} // namespace

std::int32_t accumulate(std::int32_t given)
{
    using Local = std::int32_t;

    struct Pair
    {
        std::int32_t first;
        std::int32_t second;
    };

    std::int32_t  depth  = 0;
    const Guard   guard(depth);
    const Local   scaled = given * step;
    const Pair    both{ scaled, given };
    const Reading reading{ both.first + both.second };

    return reading.value;
}
} // namespace corpus
