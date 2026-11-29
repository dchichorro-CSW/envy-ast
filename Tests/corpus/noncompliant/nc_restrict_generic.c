/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_restrict_generic.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.14 (R031).
********************************************************************************
*/

/* R031 (8.14) non-compliant: the type an association of a generic selection names is a
   type name written in an expression, like the one in a cast or sizeof, and restrict
   there is a use of the qualifier the rule forbids. Until 2026-10-16 only casts, sizeof,
   _Alignof, compound literals and va_arg were asked. A macro spells each type, so each is
   reported once, where it is spelled. The qualified associations can never be chosen,
   which chapter 23 reports at the expansion (R197, R198). */
#include <stdint.h>

#define KIND_OF(x) _Generic((x), int32_t *restrict: 1, default: 0)                     //@ R031
#define WIDTH_OF(x) _Generic((x), uint8_t *restrict: 8, uint16_t *restrict: 16, default: 0) //@ R031 R031
#define IS_TEXT(x) _Generic((x), char *restrict: 1, default: 0)                        //@ R031

static int32_t kinds(int32_t* p, uint8_t* q, char* s);
static int32_t kinds(int32_t* p, uint8_t* q, char* s)
{
    return KIND_OF(p) + WIDTH_OF(q) + IS_TEXT(s); //@ R197 R197 R197 R198 R198 R198
}
