/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_const_ref_ctor_bases.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 non-compliant -- MISRA C++:2023 Rule 10.1.1 in a base or a delegated constructor's
 * initializer: the parameter, or its address, goes to a constructor that takes a pointer
 * or a reference to const, and the body does nothing more, so the parameter's target
 * could be const. Only a member's initializer was read until 2026-10-18, and since the
 * batch's first cut the walk gave up at any constructor; both halves are reported now.
 */
#include <cstdint>

namespace corpus
{
struct Item
{
    std::uint32_t value;
};

class ViewByPointer
{
public:
    explicit ViewByPointer(const Item* item) : item_(item)
    {
    }

    std::uint32_t value() const
    {
        return item_->value;
    }

protected:
    ~ViewByPointer() = default;

private:
    const Item* item_;
};

class ViewByReference
{
public:
    explicit ViewByReference(const Item& item) : item_(item)
    {
    }

    std::uint32_t value() const
    {
        return item_.value;
    }

protected:
    ~ViewByReference() = default;

private:
    const Item& item_;
};

class PointerViewFromPtr : public ViewByPointer
{
public:
    explicit PointerViewFromPtr(Item* item) : ViewByPointer(item)          //@ R392
    {
    }
};

class PointerViewFromRef : public ViewByPointer
{
public:
    explicit PointerViewFromRef(Item& item) : ViewByPointer(&item)         //@ R392
    {
    }
};

class ReferenceViewFromRef : public ViewByReference
{
public:
    explicit ReferenceViewFromRef(Item& item) : ViewByReference(item)      //@ R392
    {
    }
};

class ReferenceViewFromPtr : public ViewByReference
{
public:
    explicit ReferenceViewFromPtr(Item* item) : ViewByReference(*item)     //@ R392
    {
    }
};

class Delegating
{
public:
    explicit Delegating(const Item* item) : item_(item)
    {
    }

    Delegating(Item* item, std::uint32_t) : Delegating(item)               //@ R392
    {
    }

    Delegating(Item& item, std::uint8_t) : Delegating(&item)               //@ R392
    {
    }

    std::uint32_t value() const
    {
        return item_->value;
    }

private:
    const Item* item_;
};
} // namespace corpus
