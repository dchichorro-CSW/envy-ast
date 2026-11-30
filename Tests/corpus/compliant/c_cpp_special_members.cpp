/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_special_members.cpp
* Description: Compliant case for MISRA C++:2023 Rules 15.0.2 and 18.3.1 (R416, R429).
********************************************************************************
*/

/*
 * R416 / R429 compliant — MISRA C++:2023 Rules 15.0.2 and 18.3.1.
 *
 * The four signatures the standard writes out, and the two spellings of a
 * last-ditch handler.
 *
 * Only *user-provided* members are in scope of 15.0.2, which is why the defaulted
 * class here says nothing: a member the language writes gets these properties
 * right by construction, and asking an author to restate them would be asking for
 * the code the '= default' exists to avoid.
 */
#include <cstdint>

namespace corpus
{
class Written
{
public:
    Written() = default;

    Written(Written const& other);
    Written(Written&& other) noexcept;

    Written& operator=(Written const& other) &;
    Written& operator=(Written&& other) & noexcept;

    // Written out for the same reason the operations are: Rule 15.0.1 obliges a
    // class that customizes a copy or move to customize the destructor too.
    ~Written()
    {
        held = 0;
    }

private:
    std::int32_t held = 0;
};

class Defaulted
{
public:
    Defaulted() = default;

    Defaulted(Defaulted const& other) = default;
    Defaulted(Defaulted&& other)      = default;

    Defaulted& operator=(Defaulted const& other) = default;
    Defaulted& operator=(Defaulted&& other)      = default;

    ~Defaulted() = default;
};

class Unmovable
{
public:
    Unmovable() = default;

    // Deleting a member is not providing one, so the rule does not apply to it.
    Unmovable(Unmovable const& other)            = delete;
    Unmovable& operator=(Unmovable const& other) = delete;

    ~Unmovable() = default;
};

void work();
} // namespace corpus

// A function-try-block is the second spelling the standard shows, and covers the
// whole of main including the initialization of anything declared in it.
int main()
try
{
    corpus::work();

    return 0;
}
catch (...)
{
    return 1;
}
