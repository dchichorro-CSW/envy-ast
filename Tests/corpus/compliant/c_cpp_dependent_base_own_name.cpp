/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_dependent_base_own_name.cpp
* Description: Compliant case for MISRA C++:2023 Rule 6.4.3 (R336).
********************************************************************************
*/

/*
 * R336 compliant — MISRA C++:2023 Rule 6.4.3 and a class's own name. Inside a class
 * its name is found in its own scope, as the injected-class-name, before any base is
 * searched -- from its members and its member classes alike -- so a dependent base
 * that happens to have a member of the same name changes nothing. The three shapes are
 * a container's iterator deriving from an iterator template of the same name, an
 * allocator deriving from std::allocator, and a checked vector over a vector of the
 * same name in another namespace: each writes its own name where its base declares
 * one.
 */
#include <cstddef>
#include <cstdint>
#include <memory>

namespace corpus
{
namespace detail
{
template <typename Category, typename T>
struct iterator
{
    using value_type = T;
};

template <typename T>
struct vector
{
    T*          data;
    std::size_t size;
};
} // namespace detail

struct forward_tag
{
};

template <typename T>
class ring
{
public:
    class iterator : public detail::iterator<forward_tag, T>
    {
    public:
        explicit iterator(T* const at) : at(at)
        {
        }

        iterator& operator++() &
        {
            ++at;

            return *this;
        }

        friend bool operator==(const iterator& left, const iterator& right)
        {
            return left.at == right.at;
        }

        T operator*() const
        {
            return *at;
        }

    private:
        T* at;
    };

    iterator begin()
    {
        return iterator(&first);
    }

private:
    T first{};
};

namespace pool
{
template <typename T>
class allocator : private std::allocator<T>
{
public:
    allocator() = default;
    allocator(const allocator&) = default;
    allocator& operator=(const allocator&) = default;
    ~allocator() = default;
};
} // namespace pool

namespace lib
{
template <typename T>
class vector : public detail::vector<T>
{
public:
    vector() = default;
    vector(const vector& other) = default;
    vector& operator=(const vector& other) = default;
    ~vector() = default;

    struct handle
    {
        const vector* owner;
    };

    handle take() const
    {
        return handle{ this };
    }
};
} // namespace lib

std::int32_t use()
{
    ring<std::int32_t>               numbers{};
    ring<std::int32_t>::iterator     at = numbers.begin();
    const pool::allocator<std::int32_t> first{};
    const pool::allocator<std::int32_t> second(first);
    const lib::vector<std::int32_t>  checked{};
    const lib::vector<std::int32_t>  copied(checked);

    ++at;
    static_cast<void>(second);

    return (copied.take().owner == nullptr) ? 0 : *at;
}
} // namespace corpus
