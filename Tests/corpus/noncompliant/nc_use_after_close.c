/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_use_after_close.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.6 (R179).
********************************************************************************
*/

/* R179 non-compliant: a stream pointer used after its stream was closed. The Standard
   makes the pointer's value indeterminate at that point, so even copying it is
   undefined — which is why the second case below is a breach and not merely untidy.

   Both are the standard's own example. Rule 21.6 bans the input/output functions
   outright, so R153 fires on each call as well. */

#include <stdio.h>

static void write_after_closing(void);
static void write_after_closing(void)
{
    FILE* fp = fopen("tmp", "w");       //@ R153

    (void)fclose(fp);                   //@ R153
    (void)fprintf(fp, "?");             //@ R153 R179
}

/* Where a copied stream pointer would end up; copying it at all is the breach. */
static FILE* g_saved;

static void copy_after_closing(void);
static void copy_after_closing(void)
{
    FILE* fp = fopen("tmp", "w");       //@ R153

    (void)fclose(fp);                   //@ R153
    g_saved = fp;                       //@ R179
}

static void close_it_twice(void);
static void close_it_twice(void)
{
    FILE* fp = fopen("tmp", "w");       //@ R153

    (void)fclose(fp);                   //@ R153
    (void)fclose(fp);                   //@ R153 R179
}
