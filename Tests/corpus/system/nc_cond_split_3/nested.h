/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nested.h
* Description: Header of the whole-program case nc_cond_split_3.
********************************************************************************
*/

/* R148 non-compliant: nested conditionals, and only the OUTER one is left open.
 *
 * The inner #if is opened and closed here, so it is fine; the outer one is
 * closed by the includer, which is the defect. Worth its own case because it
 * pins which of two nested directives the finding lands on — an #endif matches
 * the nearest open #if, so the one reported is the outer one even though the
 * unmatched #endif is written after both. */
#if defined(OUTER)   //@ R148
#if defined(INNER)
#endif
