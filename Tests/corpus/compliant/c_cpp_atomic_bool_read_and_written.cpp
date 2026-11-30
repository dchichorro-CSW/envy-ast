/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_atomic_bool_read_and_written.cpp
* Description: Compliant case for MISRA C++:2023 Rules 7.0.1 and 7.0.2 (R347, R348).
********************************************************************************
*/

// R347 and R348 (MISRA C++ Rules 7.0.1 and 7.0.2) compliant: a bool held in C11's '_Atomic(
// bool )', which Clang accepts in C++, written from a bool and from a literal -- by
// assignment and by a default member initializer -- and read into a bool, tested beside
// another bool, as a conditional's condition and under '!'. Storing a bool into its atomic
// form and reading it back each pass through a conversion between the atomic and the plain
// type (CK_NonAtomicToAtomic, CK_AtomicToNonAtomic), which changes nothing about the value:
// it is a bool on both sides. R347 reported every write and R348 every read until
// 2026-10-22.
#include <cstdint>

namespace corpus
{
    class Gate
    {
    public:
        void set(bool value)
        {
            open_ = value;
        }

        void close()
        {
            open_ = false;
        }

        bool is_open()
        {
            const bool now = open_;

            return now;
        }

        bool both(bool other)
        {
            return other && open_;
        }

        std::int32_t as_count()
        {
            return open_ ? 1 : 0;
        }

        bool flipped()
        {
            return !open_;
        }

    private:
        _Atomic(bool) open_ = false;
    };
} // namespace corpus
