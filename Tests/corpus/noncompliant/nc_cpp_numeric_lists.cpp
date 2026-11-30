/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_numeric_lists.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

/*
 * R352 — MISRA C++:2023 Rule 7.0.6 over the constructor calls a braced list makes. A
 * sub-list that initializes an element of class type is a constructor call that exists
 * only in the list's semantic form, which the traversal never visits; its arguments are
 * judged as a constructor's are (the feasibility review's amendment 4) -- in an array, in
 * an aggregate's member and in a std::initializer_list -- against the control written as
 * an ordinary constructor call.
 */
#include <cstdint>
#include <vector>

namespace corpus
{
    struct Point
    {
        Point(float x, float y);

        float x;
        float y;
    };

    struct Holder
    {
        Point point;
    };

    float lists()
    {
        const Point              control(1, 2);               //@ R352 R352
        const Point              array[2] = { { 1, 2 }, { 3, 4 } }; //@ R352 R352 R352 R352 R399
        const Holder             holder{ { 5, 6 } };           //@ R352 R352
        const std::vector<Point> points = { { 7, 8 } };        //@ R352 R352

        return control.x + array[1].y + holder.point.x + points.front().y;
    }
} // namespace corpus
