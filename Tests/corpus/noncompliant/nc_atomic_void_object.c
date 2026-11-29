/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_atomic_void_object.c
* Description: Non-compliant case for MISRA C:2025 Rule 11.10 (R112).
********************************************************************************
*/

/* R112 non-compliant: the atomic qualifier applied to void.
 *
 * Answered from Clang's own diagnostic rather than from the tree: the recovered
 * declaration keeps no trace of the qualifier, which is why this guideline sat
 * blocked until the diagnostic surface existed.
 *
 * R042 is expected alongside it and is not incidental noise: _Atomic void is a
 * compile error, so the object cannot be given the prior declaration Rule 8.4
 * asks for without repeating the same error in a header. */
_Atomic void shared_nothing;   //@ R112 R042
