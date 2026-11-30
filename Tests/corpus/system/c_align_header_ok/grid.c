/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: grid.c
* Description: Source file of the whole-program case c_align_header_ok.
********************************************************************************
*/

/* R039 compliant: the definition repeats the same explicit alignment the header
   declares, so every declaration of shared_grid agrees (and it compiles, unlike a
   mismatch, which C11 itself rejects within one translation unit). */
#include "grid.h"

_Alignas(16) int shared_grid[4] = { 0 };   //@ R207
