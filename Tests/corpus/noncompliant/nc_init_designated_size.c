/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_designated_size.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.5 (R093).
********************************************************************************
*/

/* R093 non-compliant: arrays initialized with designators but left to take their size
   from the highest index used, which Rule 9.5 forbids — the length is then hard to
   judge and changes silently as soon as an element is added or removed. */
static int g_sparse[] = {[2] = 7};                 //@ R093 R207

static int g_flags[] = {[0] = 1, [3] = 1};         //@ R093 R207

static char g_map[] = {[1] = 'a'};          //@ R093

static int sparse_head(void);               //@ R207
static int sparse_head(void)                //@ R207
{
    return g_sparse[0] + g_flags[0] + (int)g_map[0];
}
