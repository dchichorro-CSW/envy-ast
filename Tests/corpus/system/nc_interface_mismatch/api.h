/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: api.h
* Description: Header of the whole-program case nc_interface_mismatch.
********************************************************************************
*/

/* The declarations every file below is measured against. */
#ifndef API_H
#define API_H

typedef int width_t;   //@ R207
typedef int height_t;   //@ R207

extern int divide(int num, int den);   //@ R207 R207 R207
extern void clamp(int *const value);   //@ R207
extern width_t area(width_t w, height_t h);
extern int limit;   //@ R207

/* A second file defines this returning a differently-named type. */
extern int startup(void);   //@ R207

#endif
