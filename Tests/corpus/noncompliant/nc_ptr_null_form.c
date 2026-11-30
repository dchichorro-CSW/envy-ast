/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ptr_null_form.c
* Description: Non-compliant case for MISRA C:2025 Rule 11.9 (R111).
********************************************************************************
*/

/* R111 non-compliant: a null pointer constant written as a bare integer rather than
   as the standard macro, which Rule 11.9 forbids — a reader cannot tell it from an
   arithmetic zero.

   R113 non-compliant: pointers tested against null implicitly, which Rule 11.11
   forbids. Such a condition is not essentially Boolean either, so Rule 14.4 reports it
   as well — the two guidelines overlap deliberately, and C:2025 cross-references them. */
static int first_or_zero(const int* values); //@ R207 R207
static int first_or_zero(const int* values) //@ R207 R207
{
    const int* cursor = 0;      //@ R111 R207
    int        result = 0;                  //@ R207

    if (values)                 //@ R030 R113
    {
        cursor = values;
    }

    if (!cursor)                //@ R113
    {
        result = 0;
    }
    else
    {
        result = *cursor;
    }

    if (cursor != 0)            //@ R111
    {
        result = result + 1;
    }

    return result;
}
