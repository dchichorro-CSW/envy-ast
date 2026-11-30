/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_dtor_throwing.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 18.4.1 (R432).
********************************************************************************
*/

/*
 * R432 (MISRA C++:2023 Rule 18.4.1) — a destructor that says it may throw.
 *
 * The companion to c_cpp_dtor_implicit_noexcept.cpp. Respecting the language's
 * implicit noexcept must not switch the rule off: a destructor carrying an explicit
 * potentially-throwing specification is exactly what the rule is about, whether it is
 * written in a class or in a class template.
 */
#include <cstdint>

namespace corpus
{
    void release(void* p) noexcept;

    class Throwing
    {
    public:
        ~Throwing() noexcept(false)             //@ R432
        {
            release(data);
        }

    private:
        void* data = nullptr;
    };

    class AlsoThrowing
    {
    public:
        ~AlsoThrowing() noexcept(false)         //@ R432
        {
            release(data);
        }

    private:
        void* data = nullptr;
    };

    template <typename T>
    class ThrowingTemplate
    {
    public:
        ~ThrowingTemplate() noexcept(false)     //@ R432
        {
            release(nullptr);
        }

    private:
        T* data = nullptr;
    };

    void use() noexcept
    {
        Throwing                       a;
        AlsoThrowing                   b;
        ThrowingTemplate<std::int32_t> c;

        static_cast<void>(a);
        static_cast<void>(b);
        static_cast<void>(c);
    }
}
