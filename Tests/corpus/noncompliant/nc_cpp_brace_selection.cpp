/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_brace_selection.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 9.3.1 (R381).
********************************************************************************
*/

/*
 * R381 non-compliant: the body of a selection-statement is not a compound
 * statement. MISRA C++:2023 Rule 9.3.1 covers if, else and switch alike.
 */
#include <cstdint>
namespace corpus
{
std::int32_t classify(std::int32_t value)
{
    std::int32_t result = 0; //@ R302

    if (value > 0)                          //@ R381
        result = 1; //@ R302

    if (value < 0)
    {
        result = -1;
    }
    else                                    //@ R381
        result = 0;

    // Rule 9.4.2 as well as 9.3.1, and both correctly: this switch also has a
    // single branch and no default label.
    switch (value)                          //@ R381 R383 R383
        case 0:
            result = 0;

    return result;
}

} // namespace corpus