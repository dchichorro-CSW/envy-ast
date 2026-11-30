/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_const_ref_ctor_bases.cpp
* Description: Compliant case for MISRA C++:2023 Rule 10.1.1 (R392).
********************************************************************************
*/

/*
 * R392 compliant -- MISRA C++:2023 Rule 10.1.1's second exception in a base or a
 * delegated constructor's initializer: the parameter, or its address, goes to a
 * constructor that takes a pointer or a reference to non-const, so its target cannot be
 * const without changing that constructor too. Until 2026-10-18 only a member's
 * initializer was read, and every one of these was reported. Each constructor taking a
 * reference stands beside its twin taking a pointer, and neither is reported.
 */
#include <cstdint>

namespace corpus
{
struct Item
{
    std::uint32_t value;
};

class EditorByPointer
{
public:
    explicit EditorByPointer(Item* item) : item_(item)
    {
    }

    void reset()
    {
        item_->value = 0U;
    }

protected:
    ~EditorByPointer() = default;

private:
    Item* item_;
};

class EditorByReference
{
public:
    explicit EditorByReference(Item& item) : item_(item)
    {
    }

    void reset()
    {
        item_.value = 0U;
    }

protected:
    ~EditorByReference() = default;

private:
    Item& item_;
};

class PointerEditorFromPtr : public EditorByPointer
{
public:
    explicit PointerEditorFromPtr(Item* item) : EditorByPointer(item)
    {
    }
};

class PointerEditorFromRef : public EditorByPointer
{
public:
    explicit PointerEditorFromRef(Item& item) : EditorByPointer(&item)
    {
    }
};

class ReferenceEditorFromRef : public EditorByReference
{
public:
    explicit ReferenceEditorFromRef(Item& item) : EditorByReference(item)
    {
    }
};

class ReferenceEditorFromPtr : public EditorByReference
{
public:
    explicit ReferenceEditorFromPtr(Item* item) : EditorByReference(*item)
    {
    }
};

class Delegating
{
public:
    explicit Delegating(Item* item) : item_(item)
    {
    }

    Delegating(Item* item, std::uint32_t) : Delegating(item)
    {
    }

    Delegating(Item& item, std::uint8_t) : Delegating(&item)
    {
    }

    void reset()
    {
        item_->value = 0U;
    }

private:
    Item* item_;
};
} // namespace corpus
