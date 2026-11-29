/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_escaping_address_beside_truth_value.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 6.8.3 (R343).
********************************************************************************
*/

/*
 * R343 non-compliant — MISRA C++:2023 Rule 6.8.3, the address of a local stored as an
 * address where it outlives the local -- in a static pointer, in the caller's pointer
 * through a pointer and a reference parameter, in a member of the object a member
 * function is called on, and in a pointer of an enclosing scope -- each beside the same
 * address converted to bool, which stores a truth value and carries only Rule 7.0.2's
 * finding (R343 reported each of those until 2026-10-22).
 */
#include <cstdint>

namespace corpus
{
    std::int32_t* g_kept = nullptr; //@ R340
    bool          g_flag = false;   //@ R340

    void stored_in_statics()
    {
        std::int32_t value = 0;

        g_kept = &value; //@ R343
        g_flag = &value; //@ R348
    }

    void stored_through_pointers(std::int32_t** out, bool* flag)
    {
        std::int32_t value = 0;

        *out  = &value; //@ R343
        *flag = &value; //@ R348
    }

    void stored_through_references(std::int32_t*& out, bool& flag)
    {
        std::int32_t value = 0;

        out  = &value; //@ R343
        flag = &value; //@ R348
    }

    struct Watcher
    {
        const std::int32_t* last = nullptr;
        bool                seen = false;

        void note()
        {
            std::int32_t value = 0;

            last = &value; //@ R343
            seen = &value; //@ R348
        }
    };

    bool stored_in_an_enclosing_scope(bool first)
    {
        const std::int32_t* kept = nullptr;
        bool                seen = false;

        if (first)
        {
            std::int32_t value = 0;

            kept = &value; //@ R343
            seen = &value; //@ R348
        }

        return seen && (kept != nullptr);
    }
} // namespace corpus
