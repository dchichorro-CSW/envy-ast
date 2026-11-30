/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_ctor_const_calls.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 in a constructor's initializer list: a
 * const member function called on the object, or the object handed to a parameter that is
 * a reference to const, reads it and modifies nothing, so the parameter's target could be
 * const. Each constructor taking a reference stands beside its twin taking a pointer, and
 * both are reported.
 */
#include <cstdint>

namespace corpus
{
class Queue
{
public:
    std::int32_t peek() const
    {
        return count_;
    }

private:
    std::int32_t count_ = 0;
};

std::int32_t measure(const Queue& queue);
std::int32_t measure(const Queue& queue)
{
    return queue.peek();
}

class PeekerRef
{
public:
    explicit PeekerRef(Queue& queue) : seen_(queue.peek())      //@ R392
    {
    }

    std::int32_t seen() const
    {
        return seen_;
    }

private:
    std::int32_t seen_;
};

class PeekerPtr
{
public:
    explicit PeekerPtr(Queue* queue) : seen_(queue->peek())     //@ R392
    {
    }

    std::int32_t seen() const
    {
        return seen_;
    }

private:
    std::int32_t seen_;
};

class MeterRef
{
public:
    explicit MeterRef(Queue& queue) : size_(measure(queue))     //@ R392
    {
    }

    std::int32_t size() const
    {
        return size_;
    }

private:
    std::int32_t size_;
};

class MeterPtr
{
public:
    explicit MeterPtr(Queue* queue) : size_(measure(*queue))    //@ R392
    {
    }

    std::int32_t size() const
    {
        return size_;
    }

private:
    std::int32_t size_;
};
} // namespace corpus
