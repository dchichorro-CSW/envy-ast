/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: token.h
* Description: Header of the whole-program case nc_union_defined_nowhere.
********************************************************************************
*/

/* R133 (19.2): a union the program declares and never defines, beside one it does. The
   keyword naming 'token' is reported wherever it is written -- here once, however many
   units include the header, and in each unit's own uses -- because no unit's code
   defines it; the union 'other', which one unit does define, is a different union and
   withdraws nothing. The finding names the union it is about. */
#ifndef NC_UNION_DEFINED_NOWHERE_TOKEN_H
#define NC_UNION_DEFINED_NOWHERE_TOKEN_H

#include <stdint.h>

union token;                                  //@ R133

int32_t token_count(const union token* value); //@ R133
int32_t token_size(void);

#endif
