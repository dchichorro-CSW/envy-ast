/* The project's own interface, written with the vendor's macros. */
#ifndef NAMES_H
#define NAMES_H

#include <stdint.h>
#include "vendor.h"

extern int32_t data;

VENDOR_CALLBACK(callback_t);
VENDOR_PROTOTYPE(vendor_entry);

int32_t use_names(callback_t callback);
void    reset_names(void);
int32_t read_data(void);

#endif
