/* The interface of user.c, and a second function the program only declares, whose
   parameter is named like defs.c's static object -- Rule 5.9, which asks a name defined
   with internal linkage to be unique across the program. */
#ifndef NC_DEFINING_NAME_PROTOTYPE_PARAMS_USER_H
#define NC_DEFINING_NAME_PROTOTYPE_PARAMS_USER_H

#include <stdint.h>

extern int32_t user_total(void);

extern int32_t declared_only(int32_t s_hidden);  //@ R071

#endif
