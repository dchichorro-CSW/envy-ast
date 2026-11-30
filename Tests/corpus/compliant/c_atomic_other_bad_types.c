/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_atomic_other_bad_types.c
* Description: Compliant case for MISRA C:2025 Rule 11.10 (R112).
********************************************************************************
*/

/* R112 compliant with respect to 11.10: _Atomic misapplied to types that are NOT
 * void.
 *
 * Every declaration here is a compile error, and every one raises the SAME Clang
 * diagnostic that R112 keys on (err_atomic_specifier_bad_type). None of them is
 * Rule 11.10, which is about void alone. This is the fixture that pins the
 * narrowing: without it, matching the diagnostic ID would report all three.
 *
 * The R042 markers say only that an erroneous declaration cannot also carry the
 * prior declaration Rule 8.4 wants. What matters here is the ABSENCE of R112. */
#include <stdint.h>

typedef int32_t array_t[4];
typedef int32_t func_t(void);

_Atomic array_t             wrong_array;      //@ R042
_Atomic func_t*             wrong_function;   //@ R042
struct incomplete_s;
_Atomic struct incomplete_s wrong_struct;     //@ R042
