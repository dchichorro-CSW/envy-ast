/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_unnecessary_write_initializers.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 0.1.1 (R302).
********************************************************************************
*/

/*
 * R302 non-compliant — MISRA C++:2023 Rule 0.1.1 and what an initialization writes. The
 * guideline's own example of a part observed, written with braces, with default member
 * initializers, with both, and with a constructor whose member initializers zero every
 * member: each is one write of the whole object, so the first write of a member
 * overwrites nothing, the second write of it overwrites the first unread, and the
 * member written last is observed with the rest -- one finding, on the same line, each
 * way the class is spelled. And an object a constructor gave every member a value is
 * overwritten unread when the whole of it is assigned before anything reads it -- one
 * finding for the whole object, not one per member.
 */
#include <cstdint>

namespace corpus
{
struct PointBraced
{
    std::int32_t x;
    std::int32_t y;
    std::int32_t z;
    std::int32_t t;
};

struct PointDefaults
{
    std::int32_t x = 0;
    std::int32_t y = 0;
    std::int32_t z = 0;
    std::int32_t t = 0;
};

struct PointZeroed
{
    std::int32_t x;
    std::int32_t y;
    std::int32_t z;
    std::int32_t t;

    PointZeroed() : x(0), y(0), z(0), t(0)
    {
    }

    PointZeroed(std::int32_t across, std::int32_t down) : x(across), y(down), z(0), t(0)
    {
    }
};

PointZeroed make_point();

std::int32_t part_observed_braced()
{
    PointBraced point{};
    point.x = 2;
    point.x = 3; //@ R302
    point.z = 4;
    return point.y;
}

std::int32_t part_observed_defaults()
{
    PointDefaults point;
    point.x = 2;
    point.x = 3; //@ R302
    point.z = 4;
    return point.y;
}

std::int32_t part_observed_defaults_braced()
{
    PointDefaults point{};
    point.x = 2;
    point.x = 3; //@ R302
    point.z = 4;
    return point.y;
}

std::int32_t part_observed_zeroed()
{
    PointZeroed point;
    point.x = 2;
    point.x = 3; //@ R302
    point.z = 4;
    return point.y;
}

std::int32_t whole_after_constructor()
{
    PointZeroed point;
    point = make_point(); //@ R302
    return point.x;
}

std::int32_t whole_after_value_constructor()
{
    PointZeroed point{ 1, 2 };
    point = make_point(); //@ R302
    return point.t;
}
} // namespace corpus
