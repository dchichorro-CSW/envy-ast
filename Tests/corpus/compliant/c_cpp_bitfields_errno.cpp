/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_bitfields_errno.cpp
* Description: Compliant case for MISRA C++:2023 Rules 12.2.2 and 22.4.1 (R405, R464).
********************************************************************************
*/

/*
 * R405 / R464 compliant. Every bit-field has an unsigned integer type, or an
 * enumeration with a fixed underlying type all of whose enumerators fit in the
 * field — the two forms Rule 12.2.2 calls appropriate. errno is only ever cleared
 * with the literal zero and then read, which is what Rule 22.4.1 permits.
 *
 * The bit-fields still draw Rule 12.2.1, which advises against declaring one at
 * all, so this file cannot be free of findings and is not: the markers are on the
 * declarations. What it guards is that 12.2.2 stays silent on an appropriate type.
 */
#include <cerrno>
#include <cstdint>

namespace corpus
{
enum class Mode : std::uint8_t
{
    idle = 0,
    busy = 1,
    done = 2
};

struct Registers
{
    std::uint32_t enabled : 1;              //@ R404
    std::uint32_t channel : 4;              //@ R404
    Mode          mode : 2;                 //@ R404
    bool          ready : 1;                //@ R404
};

std::int32_t call_and_check()
{
    errno = 0;
    return errno;
}
} // namespace corpus
