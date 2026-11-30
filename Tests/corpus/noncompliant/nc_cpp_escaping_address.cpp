/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_escaping_address.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.3 (R343).
********************************************************************************
*/

/*
 * R343 non-compliant — MISRA C++:2023 Rule 6.8.3. An assignment must not store
 * the address of an automatic object in an object that outlives it. Once the
 * object is destroyed the stored address is indeterminate, and any use of it —
 * including reading it back — is undefined.
 *
 * The companion to Rule 6.8.2: that rule catches the address leaving on a
 * return, this one catches it being stored where it is still there afterwards.
 *
 * Note what the destination may be. It need not be a global: an automatic object
 * declared in an *enclosing* scope outlives one declared in a nested block, and
 * the standard's own non-compliant example is exactly that.
 */
#include <cstdint>

namespace corpus
{
std::int8_t* file_scope_pointer = nullptr;  //@ R340

void into_an_outer_block()
{
    std::int8_t* outer = nullptr;

    {
        std::int8_t inner = 0;

        outer = &inner;                     //@ R343 R302 R302
    }
}

void an_array_name_is_an_address()
{
    std::int8_t* outer = nullptr;

    {
        std::int8_t values[4] = {};         //@ R399

        // The rule names three forms, and an array's own name is one of them: it
        // decays to the address of its first element.
        outer = values;                     //@ R343 R302 R302
    }
}

void into_a_file_scope_object()
{
    std::int8_t local = 0;

    file_scope_pointer = &local;            //@ R343
}

void into_a_static_local()
{
    static std::int8_t* kept = nullptr;     //@ R339
    std::int8_t         local = 0;

    kept = &local;                          //@ R343
}
} // namespace corpus
