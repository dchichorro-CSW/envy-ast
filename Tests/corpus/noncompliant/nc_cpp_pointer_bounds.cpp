/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pointer_bounds.cpp
* Description: Non-compliant case for R372, R373 and R374.
********************************************************************************
*/

/* R372 (8.7.1), R373 (8.7.2) and R374 (8.9.1): three rules about what pointer
   arithmetic and pointer comparison may do.

   All three are Undecidable, and all three have the same decidable core: the case
   where the syntax tree settles it completely. For 8.7.1 that is a constant offset
   into an array whose declaration states its size; for the other two it is a pair
   of pointers whose origins are both written down and are different objects. Where
   an index is computed or an origin cannot be told, nothing is claimed.

   MISRA C states all three, and 8.7.2 word for word. **8.7.1 differs from its C
   twin in one place**: C's Rule 18.1 also forbids *dereferencing* a one-past-the-
   end pointer, while C++ hands that to Rule 4.1.3 — so 'a[10]' on a ten-element
   array is a C finding and not a C++ one. Only beyond that is reported here. */
#include <cstddef>
#include <cstdint>

namespace corpus
{
    void arithmetic_out_of_bounds()
    {
        std::int32_t values[10] = {}; //@ R399

        std::int32_t* first = &values[0];  // within bounds //@ R302
        std::int32_t* last  = values + 10; // one beyond is well defined //@ R302

        std::int32_t* beyond = values + 11; //@ R372 R302

        ++first; //@ R302

        values[-1] = 0; //@ R372

        // Compliant in C++, and a finding under C Rule 18.1: forming the pointer is
        // well defined, and only the dereference is not — which is another rule.
        values[10] = 0;

        static_cast<void>(last);
        static_cast<void>(beyond);
    }

    void nested_arrays()
    {
        std::int32_t grid[5][2] = {}; //@ R399 R302

        grid[3][1] = 0; // within bounds //@ R302

        grid[2][3] = 0; //@ R372 R302
    }

    void subtraction_and_comparison(std::int32_t* given) //@ R392
    {
        std::int32_t first[10]  = {}; //@ R399
        std::int32_t second[10] = {}; //@ R399

        std::int32_t* into_first  = &first[1];
        std::int32_t* into_second = &second[0];

        std::ptrdiff_t within = into_first - first; // one array //@ R302

        std::ptrdiff_t across = into_first - into_second; //@ R373 R302

        std::ptrdiff_t unknown = given - into_first; // origin of 'given' is not known //@ R302

        if (into_first < first) // compliant — the same array
        {
            static_cast<void>(within);
        }

        if (into_first < into_second) //@ R374
        {
            static_cast<void>(across);
        }

        static_cast<void>(unknown);
    }
} // namespace corpus
