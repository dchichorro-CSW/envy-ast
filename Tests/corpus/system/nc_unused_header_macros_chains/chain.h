/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: chain.h
* Description: Header of the whole-program case nc_unused_header_macros_chains.
********************************************************************************
*/

/* Read by both units. */
#ifndef NC_UNUSED_HEADER_MACROS_CHAIN_H
#define NC_UNUSED_HEADER_MACROS_CHAIN_H

#include <stdint.h>

#define CHAIN_INNER 1U                                  //@ R055
#define CHAIN_OUTER (CHAIN_INNER + 1U)                  //@ R055
#define CHAIN_USED 3U

#endif
