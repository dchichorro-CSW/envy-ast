/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_dynamic_type_indirect_ok.cpp
* Description: Compliant case for MISRA C++:2023 Rule 15.1.1 (R417).
********************************************************************************
*/

/*
 * R417 compliant — MISRA C++:2023 Rule 15.1.1 where a constructor calls a member
 * that does not use the object's dynamic type every time it runs:
 *
 *   - the member's virtual call sits under a condition, after a return that may be
 *     taken first, or in a lambda the member only creates -- only what runs on every
 *     call is followed, so that a report rests on what the call certainly does;
 *   - the member makes no such use at all, or calls a virtual function qualified,
 *     which dispatches statically;
 *   - the member is called on another object, whose construction is over;
 *   - a default member initializer that would use it is replaced by every
 *     constructor the class declares, so it never runs.
 */
#include <cstdint>

namespace corpus
{
class Device
{
public:
    Device();
    explicit Device(Device const* other);
    explicit Device(std::int32_t start);
    virtual ~Device();
    virtual void reset();

    void maybe_reset(bool wanted);
    void reset_unless(bool skip);
    void make_resetter();
    void plain() const;
    void qualified();

private:
    std::int32_t state = probe();
    std::int32_t probe();
};

void Device::maybe_reset(bool wanted)
{
    if (wanted)
    {
        reset();
    }
}

void Device::reset_unless(bool skip)
{
    if (skip)
    {
        return;
    }

    reset();
}

void Device::make_resetter()
{
    auto later = [this]() { reset(); };

    static_cast<void>(later);
}

void Device::plain() const
{
}

void Device::qualified()
{
    Device::reset();
}

std::int32_t Device::probe()
{
    reset();

    return 0;
}

Device::Device() : state{ 0 }
{
    maybe_reset(true);
    reset_unless(true);
    make_resetter();
    plain();
    qualified();
}

Device::Device(Device const* other) : state{ 1 }
{
    other->plain();
}

Device::Device(std::int32_t start) : state{ start }
{
}
} // namespace corpus
