/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_reserved_in_header.h
* Description: Companion header of nc_pp_reserved_in_header.c.
********************************************************************************
*/

/* Companion header for nc_pp_reserved_in_header.c: a project header, so Rule 20.15 asks
   each of its #define and #undef directives. Nothing here is expanded. */
#ifndef __NC_PP_RESERVED_IN_HEADER_H
#define __NC_PP_RESERVED_IN_HEADER_H                    //@ R149

#include <stdint.h>

#define _HDR_RESERVED 1U                                //@ R149
#undef _HDR_GONE                                        //@ R139 R149
#define BUFSIZ 512U                                     //@ R149
#define CMPLX(x, y) ((x) + (y))                         //@ R149

#endif
