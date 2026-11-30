/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_restrict_generic_absent.c
* Description: Compliant case for MISRA C:2025 Rule 8.14 (R031).
********************************************************************************
*/

/* R031 (8.14) compliant: generic selections whose associations name types without the
   restrict qualifier -- plain pointers, a pointer to const, and the default association,
   which names no type at all. */
#include <stdint.h>

#define KIND_OF(x) _Generic((x), int32_t *: 1, default: 0)
#define WIDTH_OF(x) _Generic((x), uint8_t *: 8, uint16_t *: 16, default: 0)
#define IS_VIEW(x) _Generic((x), const char *: 1, default: 0)

static int32_t kinds(int32_t* p, uint8_t* q, const char* s);
static int32_t kinds(int32_t* p, uint8_t* q, const char* s)
{
    return KIND_OF(p) + WIDTH_OF(q) + IS_VIEW(s);
}
