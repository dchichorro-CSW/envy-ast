/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: names.h
* Description: Header of the whole-program case nc_defining_name_system_macro_params.
********************************************************************************
*/

/* Rules 5.8 and 5.9 (R070, R071) non-compliant: parameters named like 'count', which
   names.c defines with internal linkage, and 'data', defined there with external linkage.
   Each name is spelled in the project -- as the argument of a vendor macro, in the
   project's own macro, or written out -- so it is the project's, though a system header's
   macro may write the declaration around it. */
#ifndef NAMES_H
#define NAMES_H

#include <stdint.h>
#include "vendor.h"
#include "project.h"

extern int32_t data;

VENDOR_PROTOTYPE_NAMED(vendor_entry, count);    //@ R071
VENDOR_CALLBACK_NAMED(handler_t, data);         //@ R070
PROJECT_CALLBACK(callback_t);                   //@ R070 R071
int32_t written_out(int32_t data);              //@ R070

int32_t use_names(callback_t callback);
int32_t call_handler(handler_t handler);
void    reset_names(void);
int32_t read_data(void);

#endif
