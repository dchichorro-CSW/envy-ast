/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_macro_arguments.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 19.3.4 (R448).
********************************************************************************
*/

/*
 * R448 non-compliant — MISRA C++:2023 Rule 19.3.4. Parentheses must ensure a
 * macro argument is expanded appropriately.
 *
 * A macro argument is text, not a value. It is pasted in where the parameter
 * stands, so its tokens can end up in different sub-expressions of whatever
 * surrounds it — which is why 'SCALE( 1 + 2, 3 )' below evaluates to 7 rather
 * than the 9 a reader expects.
 *
 * This is not MISRA C Rule 20.7, which constrains the definition alone. The C++
 * rule constrains the *pair*: a parameter left unparenthesized is a breach only
 * where an argument actually arrives carrying an operator that could bind the
 * wrong way, and the finding lands at the call.
 *
 * **This rule has no compliant fixture, and cannot have one.** Rule 19.0.2
 * forbids function-like macros outright, and Rule 19.3.1 advises against the '#'
 * operator — so every construct this rule is about is one another rule already
 * objects to. The compliant forms are therefore asserted here, carrying only the
 * markers of those other rules, which still proves R448 stays silent on them.
 */
#include <cstdint>

#define SCALE(x, y) (x * y)                 //@ R356 R436
#define OFFSET(x) (x - 1)                   //@ R356 R436
#define SCALED(x, y) ((x) * (y))            //@ R436
#define AS_TEXT(x) #x                       //@ R445

namespace corpus
{
void take(std::int32_t value);
void take_text(const char* text);

void inappropriately_expanded()
{
    // '+' ranks 12 and is top-level in the argument; 'x' is not parenthesized in
    // the macro. This expands to ( 1 + 2 * 3 ).
    take(SCALE(1 + 2, 3));                  //@ R448

    // The same for the second parameter.
    take(SCALE(3, 1 + 2));                  //@ R448

    // A shift ranks 11 — still a critical operator.
    take(OFFSET(1 << 2));                   //@ R448

    // An assignment ranks 2, the lowest rank the rule reaches.
    std::int32_t held = 0;
    take(OFFSET(held = 4));                 //@ R377 R448 R302
}

void appropriately_expanded()
{
    // R448 must stay silent on all five. The macro parenthesizes its parameters,
    // which fixes every call at once and is what the rule calls the ideal.
    take(SCALED(1 + 2, 3));

    // Where the macro cannot be changed, parenthesizing the argument makes its
    // operator no longer top-level.
    take(SCALE((1 + 2), 3));

    // Nothing to bind wrongly.
    take(SCALE(4, 3));

    // A unary minus ranks 14, above the range the rule reaches.
    take(SCALE(-1, 3));

    // Stringified: the tokens become a literal, not an expression.
    take_text(AS_TEXT(1 + 2));
}
} // namespace corpus
