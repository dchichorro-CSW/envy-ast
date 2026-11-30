/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_lit_pasted.h
* Description: Companion header of c_lit_pasted.c.
********************************************************************************
*/

/* A vendor header, made a system header the way a compiler's search path would make it.
   Its macros paste a lowercase suffix and a leading zero onto what they are given. */
#ifndef C_LIT_PASTED_H
#define C_LIT_PASTED_H

#pragma GCC system_header

#define LPS_LONG(x)         x ## l
#define LPS_LEADING_ZERO(x) 0 ## x

#endif
