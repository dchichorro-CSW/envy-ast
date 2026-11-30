/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.h
* Description: Header of the whole-program case nc_defining_name_other_kinds.
********************************************************************************
*/

/* The interface of defs.c. */
#ifndef NC_DEFINING_NAME_OTHER_KINDS_DEFS_H
#define NC_DEFINING_NAME_OTHER_KINDS_DEFS_H

#include <stdint.h>

extern int32_t g_alpha;
extern int32_t g_beta;
extern int32_t g_gamma;
extern int32_t g_delta;
extern int32_t g_eps;

extern int32_t defs_total(void);
extern int32_t defs_count(void);

#endif
