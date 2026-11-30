/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_obsolescent_feature.c
* Description: Compliant case for MISRA C:2025 Rule 1.5 (R050).
********************************************************************************
*/

/* R050 compliant: the storage-class specifier is written first in every declaration,
   and the Boolean names the standard header supplies are left alone. */
#include <stdbool.h>

static int       g_plain    = 0;            //@ R207
static const int g_constant = 1;            //@ R207

static bool ready(void);
static bool ready(void)
{
    return (g_plain == 0) ? true : false;
}

static int use(void);                       //@ R207
static int use(void)                        //@ R207
{
    return ready() ? g_constant : 0;
}
