/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_init_partial_subobjects.c
* Description: Compliant case for MISRA C:2025 Rule 9.3 (R091).
********************************************************************************
*/

/* R091 (9.3) compliant: every array, and every array sub-object, initialised in full or
   by one of the three exceptions applied to THAT sub-object -- '{ 0 }' written as the
   digit, a list made only of designators, or a string for an array of characters. The
   matrix has its last row filled by '{ 0 }'; the grid has a row reached only by a
   designator; and a structure whose array member is given in full needs nothing more. */
#include <stdint.h>

#define ZERO 0

struct buffer
{
    char    name[4];
    int32_t sizes[2];
};

static float         g_matrix[2][3] = { { 0.5F, 0.25F, 0.0F }, { 0 } };
static int16_t       g_grid[2][3]   = { { 1, 2, 3 }, [ 1 ][ 2 ] = 4 };
static float         g_sparse[40]   = { [ 2 ] = 1.5F, [ 30 ] = 2.5F };
static struct buffer g_buffer       = { "ab", { 1, 2 } };
static char          g_braced[8]    = { "abc" };
static int32_t       g_macro[4]     = { ZERO };
static struct buffer g_filled       = { 0 };
static struct buffer g_sparse_member = { .sizes = { [ 1 ] = 7 } };

static int32_t use(void);
static int32_t use(void)
{
    return ( int32_t ) g_matrix[0][0] + g_grid[0][0] + ( int32_t ) g_sparse[2] + g_buffer.sizes[0] +
           ( int32_t ) g_braced[0] + g_macro[0] + g_filled.sizes[0] + g_sparse_member.sizes[1];
}
