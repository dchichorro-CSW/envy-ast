/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_ppdir_undefined_beside_defined.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 19.1.3 (R441).
********************************************************************************
*/

/*
 * R441 non-compliant -- MISRA C++:2023 Rule 19.1.3: an undefined identifier evaluated
 * beside one that is #define'd but left unreplaced. One finding per line, never two;
 * see nc_ppdir_undefined_beside_defined.c.
 */
#include <cstdint>

#define DB_FUNCTION(x) ((x) + 1)                        //@ R436
#define DB_SELF DB_SELF
#define DB_PING DB_PONG
#define DB_PONG DB_PING

#if DB_FUNCTION || DB_MISSING_ONE                       //@ R441
#endif

#if DB_SELF + DB_MISSING_TWO                            //@ R441
#endif

#if DB_PING == DB_MISSING_THREE                         //@ R441
#endif

namespace corpus
{
    std::int32_t undefined_beside_defined();

    std::int32_t undefined_beside_defined()
    {
        return DB_FUNCTION(0);
    }
} // namespace corpus
