/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: opens.hpp
* Description: Header of the whole-program case nc_cpp_cond_else.
********************************************************************************
*/

/* R440 non-compliant: the #else half of the same defect.
 *
 * MISRA C++ 19.1.2 names #else and #elif explicitly where the C wording does
 * not, and this case is here because that wider wording needed checking rather
 * than assuming: a conditional whose #else is elsewhere is still unterminated
 * in the file that opened it, so the same diagnostic answers it. */
#if defined(FEATURE_A)   //@ R440
