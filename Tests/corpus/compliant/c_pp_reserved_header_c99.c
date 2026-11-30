/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_reserved_header_c99.c
* Description: Compliant case for MISRA C:2025 Rule 20.15 (R149).
********************************************************************************
*/

/* R149 compliant: a library name of a later edition, defined in a project header of a
   C99 unit -- c_pp_reserved_header_c99.h. Rule 20.15 reads the library clause by the
   edition in hand, and CMPLX and the other names C11 introduced are no names of C99's,
   in a header as in the main file. */
//@std c99
#include "c_pp_reserved_header_c99.h"

static int32_t reserved_header_c99(void);
static int32_t reserved_header_c99(void)
{
    return 0;
}
