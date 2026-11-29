/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_macro_undef_before_define.h
* Description: Companion header of nc_macro_undef_before_define.c.
********************************************************************************
*/

/* Support file for nc_macro_undef_before_define.c: removes two names before the
   including file has defined either, so there is nothing yet for it to remove. */
#ifndef NC_MACRO_UNDEF_BEFORE_DEFINE_H
#define NC_MACRO_UNDEF_BEFORE_DEFINE_H

#undef EARLY_LIMIT                    //@ R139
#undef EARLY_SCALE                    //@ R139

#endif
