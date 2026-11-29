/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_ctor_calls.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1's third exception in a constructor's
 * initializer list: a non-const member function called on the object, or the object handed
 * to a parameter that is a reference to non-const, modifies it, as either does in a body.
 * Until 2026-10-18 the initializer list was asked only whether it bound the parameter to a
 * member, so both constructors of each pair were reported; neither is now.
 */
#include <cstdint>

namespace corpus
{
class Queue
{
public:
    std::int32_t take()
    {
        count_ = count_ - 1;

        return count_;
    }

private:
    std::int32_t count_ = 0;
};

std::int32_t drain(Queue& queue);
std::int32_t drain(Queue& queue)
{
    return queue.take();
}

class TakerRef
{
public:
    explicit TakerRef(Queue& queue) : first_(queue.take())
    {
    }

    std::int32_t first() const
    {
        return first_;
    }

private:
    std::int32_t first_;
};

class TakerPtr
{
public:
    explicit TakerPtr(Queue* queue) : first_(queue->take())
    {
    }

    std::int32_t first() const
    {
        return first_;
    }

private:
    std::int32_t first_;
};

class DrainerRef
{
public:
    explicit DrainerRef(Queue& queue) : left_(drain(queue))
    {
    }

    std::int32_t left() const
    {
        return left_;
    }

private:
    std::int32_t left_;
};

class DrainerPtr
{
public:
    explicit DrainerPtr(Queue* queue) : left_(drain(*queue))
    {
    }

    std::int32_t left() const
    {
        return left_;
    }

private:
    std::int32_t left_;
};
} // namespace corpus
