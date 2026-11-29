/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_dtor_implicit_noexcept.cpp
* Description: Compliant C++ case: destructor implicit noexcept.
********************************************************************************
*/

/*
 * Compliant for R432 (MISRA C++:2023 Rule 18.4.1), and a permanent regression case.
 *
 * The rule asks that a destructor *be* noexcept, "whether by declaration or
 * implicitly". C++11 and later give every destructor an implicit noexcept
 * ([except.spec]) unless a base or member destructor is potentially-throwing, so a
 * destructor with nothing written is already compliant.
 *
 * For an ordinary class Clang computes that specification and the check saw it. For a
 * **class template's pattern** it has not: the specification reads as EST_None, which
 * isNothrow() answers "may throw" to — so every destructor in a template container was
 * reported. ImGui's ImVector and ImStableVector were the measured case, while their
 * non-template equivalents were correctly silent.
 *
 * Nothing here may produce R432. The companion non-compliant case is
 * nc_cpp_dtor_throwing.cpp.
 */
#include <cstdint>

namespace corpus
{
    void release(void* p) noexcept;

    // The non-template shapes, which were already silent — kept so the fix cannot be
    // mistaken for switching the rule off wholesale.
    class Plain
    {
    public:
        ~Plain()
        {
            release(data);
        }

    private:
        void* data = nullptr;
    };

    class Stated
    {
    public:
        ~Stated() noexcept
        {
            release(data);
        }

    private:
        void* data = nullptr;
    };

    class Defaulted
    {
    public:
        ~Defaulted() = default;

    private:
        std::int32_t value = 0;
    };

    // The shapes the defect was actually about.
    template <typename T>
    class Vector
    {
    public:
        ~Vector()
        {
            if (data != nullptr)
            {
                release(data);
            }
        }

    private:
        T* data = nullptr;
    };

    // A template holding a template, which is the ImStableVector shape.
    template <typename T>
    class Holder
    {
    public:
        ~Holder()
        {
            release(nullptr);
        }

    private:
        Vector<T*> blocks;
    };

    void use() noexcept
    {
        Plain                     a;
        Stated                    b;
        Defaulted                 c;
        Vector<std::int32_t>      d;
        Holder<std::int32_t>      e;

        static_cast<void>(a);
        static_cast<void>(b);
        static_cast<void>(c);
        static_cast<void>(d);
        static_cast<void>(e);
    }
}
