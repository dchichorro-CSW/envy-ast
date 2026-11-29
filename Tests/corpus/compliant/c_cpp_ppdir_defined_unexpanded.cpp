/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_ppdir_defined_unexpanded.cpp
* Description: Compliant case for MISRA C++:2023 Rule 19.1.3 (R441).
********************************************************************************
*/

/*
 * R441 compliant -- MISRA C++:2023 Rule 19.1.3, the twin of MISRA C Rule 20.9:
 * identifiers a controlling expression evaluates that are #define'd although the
 * preprocessor leaves them unreplaced. See c_ppdir_defined_unexpanded.c.
 */
#include <cstdint>

#define DU_FUNCTION(x) ((x) + 1)                        //@ R436
#define DU_SELF DU_SELF
#define DU_PING DU_PONG
#define DU_PONG DU_PING
#define DU_WRAPPED DU_FUNCTION

#if DU_FUNCTION
#endif

#if DU_SELF
#endif

#if DU_PING
#endif

#if DU_WRAPPED
#endif

namespace corpus
{
    std::int32_t defined_unexpanded();

    std::int32_t defined_unexpanded()
    {
        return DU_FUNCTION(0);
    }
} // namespace corpus
