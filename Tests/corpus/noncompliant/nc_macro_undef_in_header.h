/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_undef_in_header.h
* Description: Companion header of nc_macro_undef_in_header.c.
********************************************************************************
*/

/* Support file for nc_macro_undef_in_header.c: removes names that are not the ones the
   including file left unused. */
#ifndef NC_MACRO_UNDEF_IN_HEADER_H
#define NC_MACRO_UNDEF_IN_HEADER_H

#undef OTHER_LIMIT                    //@ R139
#undef OTHER_SCALE                    //@ R139

#endif
