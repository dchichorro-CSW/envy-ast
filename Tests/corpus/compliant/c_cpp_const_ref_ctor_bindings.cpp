/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_ctor_bindings.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1's second exception, by the route a
 * constructor takes: the parameter is bound to a member that is a pointer or reference to
 * non-const, so its target cannot be const without changing the member too. The
 * initializer list is not part of the body, and until 2026-10-18 only a member named by
 * the parameter itself was asked -- so `buf_( &buffer )` from a reference was reported
 * where `buf_( buffer )` from a pointer was not, and so was `ref_( *buffer )` (fmt's
 * `writer( buffer<char> &buf )` on the spdlog build). Each constructor taking a
 * reference stands beside its twin taking a pointer, and neither is reported.
 */
#include <cstdint>

namespace corpus
{
struct Buffer
{
    std::uint8_t bytes[4];
};

class WriterRef
{
public:
    explicit WriterRef(Buffer& buffer) : buf_(&buffer)
    {
    }

    void put(std::uint8_t value)
    {
        buf_->bytes[0] = value;
    }

private:
    Buffer* buf_;
};

class WriterPtr
{
public:
    explicit WriterPtr(Buffer* buffer) : buf_(buffer)
    {
    }

    void put(std::uint8_t value)
    {
        buf_->bytes[0] = value;
    }

private:
    Buffer* buf_;
};

class AliasRef
{
public:
    explicit AliasRef(Buffer& buffer) : ref_(buffer)
    {
    }

    void put(std::uint8_t value)
    {
        ref_.bytes[1] = value;
    }

private:
    Buffer& ref_;
};

class AliasPtr
{
public:
    explicit AliasPtr(Buffer* buffer) : ref_(*buffer)
    {
    }

    void put(std::uint8_t value)
    {
        ref_.bytes[1] = value;
    }

private:
    Buffer& ref_;
};
} // namespace corpus
