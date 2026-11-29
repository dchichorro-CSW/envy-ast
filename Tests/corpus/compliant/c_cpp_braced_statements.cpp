/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_braced_statements.cpp
* Description: Compliant case for MISRA C++:2023 Rules 9.3.1 and 9.4.1 (R381, R382).
********************************************************************************
*/

/*
 * R381 / R382 compliant: every selection- and iteration-statement body is a
 * compound statement, and each if / else-if chain ends with a plain else. The
 * 'else if' form itself must not be flagged — an if that is the statement of an
 * else needs no braces of its own.
 */
#include <cstdint>
namespace corpus
{
std::int32_t classify(std::int32_t value)
{
    std::int32_t result = 0;

    if (value > 0)
    {
        result = 1;
    }
    else if (value < 0)
    {
        result = -1;
    }
    else
    {
        result = result + value;
    }

    for (std::int32_t i = 0; i < value; ++i)
    {
        result = result + i;
    }

    while (result > 100)
    {
        result = result - 100;
    }

    do
    {
        result = result + 1;
    }
    while (result < 0);

    switch (value)
    {
        case 0:
        {
            result = 0;
            break;
        }
        default:
        {
            break;
        }
    }

    return result;
}

} // namespace corpus