/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_casts.cpp
* Description: Compliant C++ case: casts.
********************************************************************************
*/

/*
 * Compliant for the explicit-cast rules, and a guard for each way they could
 * over-reach:
 *
 *  - A cast that *adds* const, or leaves the qualification alone, is not Rule
 *    8.2.3's business; only removing it is.
 *  - A cast between two pointers to function, and taking a function's address,
 *    keep a function pointer on both sides, so Rule 8.2.4 has nothing to report.
 *  - A cast from one object pointer to void, and between pointers to void, are
 *    both outside Rule 8.2.6, which is about casting *to* an object pointer.
 *  - static_cast between arithmetic types converts values, not addresses.
 *  - A POD passed through an ellipsis is what Rule 8.2.11 permits — and, unlike
 *    the types it forbids, it compiles.
 *
 * There is no pointer-to-integer cast here: Rule 8.2.7 advises against the
 * conversion outright, so no form of it belongs in a compliant fixture.
 */
#include <cstdint>

namespace corpus
{
struct Plain
{
    std::int32_t x;
};

void takes_ellipsis(std::int32_t count, ...);

using Handler   = void (*)();
using Reporter  = void (*)() noexcept;

void handler();
void reporter() noexcept;

const std::int32_t* adds_const(std::int32_t* p)
{
    // Written through, so the parameter is rightly not const-qualified — which is
    // what leaves the cast something to add.
    *p = 0;

    return const_cast<const std::int32_t*>(p);
}

Handler address_of_function()
{
    return &handler;
}

Handler drops_noexcept(Reporter r)
{
    return static_cast<Handler>(r);
}

void* to_void(std::int32_t* p)
{
    return static_cast<void*>(p);
}

const void* between_voids(void* p)
{
    return static_cast<const void*>(p);
}

std::int32_t narrowed(std::int64_t wide)
{
    return static_cast<std::int32_t>(wide);
}

void passes_a_pod()
{
    Plain plain{ 1 };
    takes_ellipsis(1, plain);
}

} // namespace corpus