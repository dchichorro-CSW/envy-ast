/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: api.h
* Description: Header of the whole-program case c_interface_consistent.
********************************************************************************
*/

/* Declarations that every definition below matches exactly. */
#ifndef API_H
#define API_H

extern int divide(int num, int den);   //@ R207 R207 R207
extern void clamp(int *const value);   //@ R207

/* Exception 2: an unnamed parameter is Rule 8.2's business, not this rule's, so a
   definition is free to name it. */
extern int scaled(int);   //@ R034 R207 R207

/* Exception 1: int, signed and signed int are one type. A declaration may spell it
   either way. */
extern signed int offset(signed value);   //@ R207 R207

/* An array declared with an unknown bound, completed by its definition. This is
   standard C and the only way to write it without duplicating the literal's length
   in the header; Lua's lua_ident and SQLite's sqlite3_version are both written so,
   and the first cut of R083 reported both. */
extern const char ident[];   //@ R035

#endif
