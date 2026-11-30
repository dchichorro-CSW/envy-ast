/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_macro_undef_in_header.h
* Description: Companion header of c_macro_undef_in_header.c.
********************************************************************************
*/

/* Support file for c_macro_undef_in_header.c: removes the macros the including file
   defined. */
#ifndef C_MACRO_UNDEF_IN_HEADER_H
#define C_MACRO_UNDEF_IN_HEADER_H

#undef LOCAL_LIMIT                    //@ R139
#undef LOCAL_SCALE                    //@ R139
#undef LOCAL_FLAG                     //@ R139

#endif
