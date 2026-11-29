/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_partial_array.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.3 (R091).
********************************************************************************
*/

/* R091 non-compliant: arrays where some elements are given values and the rest are
   left to be zeroed by a language rule the source never states, which Rule 9.3
   forbids — a deliberate zero then cannot be told from an element overlooked. */
static int g_partial[4] = {1, 2};          //@ R091 R207

static int g_single[3] = {5};              //@ R091 R207

static int g_scores[8] = {1, 2, 3}; //@ R091 R207

static int first_score(void);               //@ R207
static int first_score(void)                //@ R207
{
    return g_scores[0] + g_partial[0] + g_single[0];
}
