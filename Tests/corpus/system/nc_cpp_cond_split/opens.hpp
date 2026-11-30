/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: opens.hpp
* Description: Header of the whole-program case nc_cpp_cond_split.
********************************************************************************
*/

/* R440 non-compliant: MISRA C++ 19.1.2, the C++ statement of Rule 20.14.
 *
 * Detected by the same Clang diagnostic and reported through the same detector,
 * which picks the ID from the unit's language. */
#if defined(FEATURE_ENABLED)   //@ R440
