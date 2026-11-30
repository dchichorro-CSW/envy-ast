/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_member_init_empty_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 15.1.4 (R420).
********************************************************************************
*/

/*
 * R420 compliant — MISRA C++:2023 Rule 15.1.4 over a member of a class with nothing to
 * initialize: an empty tag, the standard library's empty function objects, a class
 * holding only empty members or deriving from an empty base. Default-initializing such
 * a member runs a trivial constructor, but there is no value it could leave
 * indeterminate, so it is initialized by every constructor there is:
 *
 *   - a constructor somebody wrote that does not name it;
 *   - a default constructor defaulted where it is declared;
 *   - the implicit default constructor of a class that is not an aggregate;
 *   - an aggregate created with no initializer -- a local, an array of them and a
 *     new-expression.
 *
 * Each was reported as leaving the member unset until 2026-10-17 (the first since
 * before the batch that added the other three); spdlog's 'mutex_' of base_sink<null_mutex>
 * was the one on the reference set.
 */
#include <cstdint>
#include <functional>

namespace corpus
{
struct Tag
{
};

struct Pair
{
    Tag first;
    Tag second;
};

struct Marked : Tag
{
};

struct QuietLock
{
    void lock() {}
    void unlock() {}
};

class Written
{
public:
    explicit Written(std::int32_t start) : value{ start } {}

    std::int32_t get() const;

private:
    Tag                     tag;
    std::less<std::int32_t> order;
    QuietLock               guard;
    std::int32_t            value;
};

class Defaulted
{
public:
    Defaulted() = default;

    std::int32_t get() const;

private:
    Pair         pair;
    Marked       marked;
    std::int32_t value = 1;
};

class Implicit
{
public:
    std::int32_t get() const;

private:
    std::equal_to<> same;
    Tag             tags[2];
    std::int32_t    value = 2;
};

struct Policies
{
    std::less<>     order;
    std::equal_to<> same;
    Pair            pair;
};

std::int32_t use_them()
{
    const Written   written{ 3 };
    const Defaulted defaulted;
    const Implicit  implicit;
    Policies        policies;
    Policies        several[2];                     //@ R399
    Policies*       made = new Policies;            //@ R456

    static_cast<void>(policies);
    static_cast<void>(several);
    delete made;                                    //@ R456

    return written.get() + defaulted.get() + implicit.get();
}
} // namespace corpus
