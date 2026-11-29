/* R440 compliant: every conditional opened here is closed here, and the #else
 * sits with its own #if. Only macros, so no declaration rule has anything to
 * say about the fixture beyond the conditionals it exists to test. */
#ifndef MIND_THE_AST_CPP_COND_BALANCED_HPP
#define MIND_THE_AST_CPP_COND_BALANCED_HPP

#if defined(FEATURE_A)
#define FEATURE_A_READY 1
#else
#define FEATURE_A_READY 0
#endif

#endif
