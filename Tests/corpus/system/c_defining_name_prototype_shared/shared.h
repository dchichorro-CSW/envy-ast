/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: shared.h
* Description: Header of the whole-program case c_defining_name_prototype_shared.
********************************************************************************
*/

/* A header two units share, with a function type and prototypes whose parameters repeat
   one another's names and the names the definitions give their own parameters. A
   parameter has no linkage, so a name it shares with another parameter reuses nothing
   that Rules 5.8 and 5.9 protect; since 2026-10-18 these are compared, and only a name
   defined with linkage is a reuse. */
#ifndef C_DEFINING_NAME_PROTOTYPE_SHARED_H
#define C_DEFINING_NAME_PROTOTYPE_SHARED_H

#include <stdint.h>

typedef int32_t (*filter_t)(int32_t sample, int32_t bound);

extern int32_t g_low;
extern int32_t g_high;

extern int32_t clamp(int32_t sample, int32_t bound);
extern int32_t apply_filter(filter_t filter, int32_t sample);
extern int32_t second_total(void);
extern int32_t second_run(int32_t sample);

#endif
