/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_atomic_bool_converted.cpp
* Description: Non-compliant case for MISRA C++:2023 Rules 7.0.1 and 7.0.2 (R347, R348).
********************************************************************************
*/

// R347 and R348 (MISRA C++ Rules 7.0.1 and 7.0.2) non-compliant: conversions from and to bool
// that cross C11's '_Atomic', which Clang accepts in C++ -- an '_Atomic( bool )' read into an
// integer, by initialization and by a cast, a bool stored into an atomic integer; an atomic
// integer read into a bool, and into an atomic bool, and an atomic pointer read into a bool.
// Each is a conversion between bool and another type, which Clang writes as a node of its own
// beside the conversion between the atomic and the plain form, and that node is the one
// reported. The atomic conversion itself is a bool on both sides where the type is bool, and
// neither rule is asked of it: R348 reported the first read and the cast as conversions to
// bool, and R347 the store into the atomic bool and its default member initializer as
// conversions from it, until 2026-10-22.
#include <cstdint>

namespace corpus
{
    class Counter
    {
    public:
        std::int32_t from_flag()
        {
            const std::int32_t n = flag_; //@ R347

            return n;
        }

        void count_flag(bool value)
        {
            count_ = value; //@ R347
        }

        std::int32_t cast_flag()
        {
            return static_cast<std::int32_t>(flag_); //@ R347
        }

        bool any()
        {
            const bool b = count_; //@ R348

            return b;
        }

        bool held()
        {
            const bool p = kept_; //@ R348

            return p;
        }

        void copy_count()
        {
            flag_ = count_; //@ R348
        }

    private:
        _Atomic(bool)          flag_  = false;
        _Atomic(std::int32_t)  count_ = 0;
        _Atomic(std::int32_t*) kept_  = nullptr;
    };
} // namespace corpus
