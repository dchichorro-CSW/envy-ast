/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_escaping_exception.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 18.5.1 (R433).
********************************************************************************
*/

/* R433 (18.5.1): a throw that leaves a function declared noexcept.

   noexcept does not stop an exception being raised — it says what happens when
   one tries to leave. There is no propagation: the program is terminated through
   std::terminate, and whether the stack is unwound first is the implementation's
   choice, so destructors may or may not run and resources may or may not be
   released.

   The rule reaches functions that are *implicitly* noexcept too, which in
   practice means every destructor, and those are where it is worth most.

   Undecidable because a called function may throw and this unit cannot always
   tell — the standard's own f3 calls a throwing function and is non-compliant,
   and that half is not claimed here. What is decided is the throw written in the
   function's own body and not caught there. */
#include <cstdint>
#include <stdexcept>

namespace corpus
{
    void may_throw(std::int32_t value);

    void throws_outright(std::int32_t value) noexcept
    {
        if (value < 0)
        {
            throw std::runtime_error("negative"); //@ R433
        }
    }

    // Caught here, so nothing leaves — the standard's f4.
    void catches_its_own(std::int32_t value) noexcept
    {
        try
        {
            throw std::runtime_error("negative");
        }
        catch (const std::exception&)
        {
            static_cast<void>(value);
        }
    }

    // A rethrow leaves the try statement it is written in, by definition — the
    // standard's f5.
    void rethrows(std::int32_t value) noexcept
    {
        try
        {
            may_throw(value);
        }
        catch (const std::exception&)
        {
            throw; //@ R433
        }
    }

    // The indirect half: this may well throw, and saying so needs to see inside
    // may_throw. Not claimed — the standard's f3.
    void calls_something_that_might(std::int32_t value) noexcept
    {
        may_throw(value);
    }

    class Resource
    {
    public:
        // A destructor is noexcept without being told to be, which is what makes
        // this the case the rule is worth most for.
        ~Resource()
        {
            throw std::runtime_error("in a destructor"); //@ R433
        }

        void ordinary()
        {
            throw std::runtime_error("fine here"); // not noexcept: nothing to say
        }
    };
} // namespace corpus
