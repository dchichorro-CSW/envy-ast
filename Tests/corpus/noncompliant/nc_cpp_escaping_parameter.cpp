/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_escaping_parameter.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.3 (R343).
********************************************************************************
*/

/*
 * R343 non-compliant — MISRA C++:2023 Rule 6.8.3 into an object the function did not
 * declare, or declared further out. The address of a local stored through a pointer
 * parameter the function never retargets, or through a reference parameter, lands in
 * the caller's object, which existed before the call; a member or an element of a
 * static object, or of a local declared in an enclosing block, outlives the block
 * that declares the source; and std::addressof takes the same address '&' does,
 * which the rule names beside it.
 *
 * Until 2026-10-17 only a variable named outright on the left was asked about, and
 * std::addressof was not read as taking an address.
 */
#include <cstdint>
#include <memory>

namespace corpus
{
struct Link
{
    std::int32_t* target;
};

Link          g_link;                           //@ R340
std::int32_t* g_slots[2];                       //@ R340 R399
std::int32_t* g_last;                           //@ R340

void through_pointer(std::int32_t** out)
{
    std::int32_t local = 0;
    *out = &local;                              //@ R343
}

void through_reference(std::int32_t*& out)
{
    std::int32_t local = 0;
    out = &local;                               //@ R343
}

void through_member_pointer(Link* link)
{
    std::int32_t local = 0;
    link->target = &local;                      //@ R343
}

void through_member_reference(Link& link)
{
    std::int32_t local = 0;
    link.target = &local;                       //@ R343
}

void into_enclosing_member()
{
    Link outer{ nullptr }; //@ R302
    {
        std::int32_t inner = 0;
        outer.target = &inner;                  //@ R343 R302
    }
    static_cast<void>(outer);
}

void into_static_parts()
{
    std::int32_t local = 0;
    g_link.target = &local;                     //@ R343
    g_slots[0]    = &local;                     //@ R343
    g_last        = std::addressof(local);      //@ R343
}
} // namespace corpus
