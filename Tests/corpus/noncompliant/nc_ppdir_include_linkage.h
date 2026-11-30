/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_include_linkage.h
* Description: Companion header of nc_ppdir_include_linkage.c.
********************************************************************************
*/

/* Companion header for nc_ppdir_include_linkage.c: the idiom, three ways. */
#ifndef NC_PPDIR_INCLUDE_LINKAGE_H
#define NC_PPDIR_INCLUDE_LINKAGE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>                                     //@ R135

#ifdef __cplusplus
}
#endif

#include <stdint.h>                                     //@ R135

#ifdef __cplusplus
extern "C"
{
#endif

#include <limits.h>                                     //@ R135

typedef int32_t linkage_t;

#ifdef __cplusplus
}
#endif

#endif
