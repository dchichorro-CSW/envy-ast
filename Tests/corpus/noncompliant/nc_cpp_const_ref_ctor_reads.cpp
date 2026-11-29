/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_ctor_reads.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 in a constructor's initializer list: the
 * object, or what a pointer it holds addresses, is only read there -- a member copied out,
 * a pointer the object holds read through -- and the body does nothing more, so the
 * parameter's target could be const. Each constructor taking a reference stands beside its
 * twin taking a pointer, and both are reported.
 */
#include <cstdint>

namespace corpus
{
struct Buffer
{
    std::uint32_t size;
    std::uint8_t* data;
};

class SizeRef
{
public:
    explicit SizeRef(Buffer& buffer) : size_(buffer.size)       //@ R392
    {
    }

    std::uint32_t size() const
    {
        return size_;
    }

private:
    std::uint32_t size_;
};

class SizePtr
{
public:
    explicit SizePtr(Buffer* buffer) : size_(buffer->size)      //@ R392
    {
    }

    std::uint32_t size() const
    {
        return size_;
    }

private:
    std::uint32_t size_;
};

class FirstRef
{
public:
    explicit FirstRef(Buffer& buffer) : first_(*buffer.data)    //@ R392
    {
    }

    std::uint8_t first() const
    {
        return first_;
    }

private:
    std::uint8_t first_;
};

class FirstPtr
{
public:
    explicit FirstPtr(Buffer* buffer) : first_(*buffer->data)   //@ R392
    {
    }

    std::uint8_t first() const
    {
        return first_;
    }

private:
    std::uint8_t first_;
};
} // namespace corpus
