/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_generic_written_out.c
* Description: Non-compliant case for MISRA C:2025 Rule 23.1 (R194).
********************************************************************************
*/

/* R194 non-compliant: a generic selection written out directly instead of in the
   body of a function-like macro. The type of the controlling expression is already
   known where it stands, so the selection decides nothing — its whole purpose is
   to let a macro adapt to whatever a caller hands it.

   The second case IS in a macro, but the controlling expression is a variable the
   macro names itself rather than one of its arguments, so it still cannot adapt. */
#define SIZE_OF_LOCAL() _Generic(g_scale, int: 1, default: 0)

static int g_scale;                         //@ R207

static int rank(int value);                 //@ R207 R207
static int rank(int value)                  //@ R207 R207
{
    return _Generic(value, int: 1, long: 2, default: 0);   //@ R194
}

static int fixed(void);                     //@ R207
static int fixed(void)                      //@ R207
{
    return SIZE_OF_LOCAL();   //@ R194
}
