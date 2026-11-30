/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_array_param.c
* Description: Compliant case for MISRA C:2025 Rule 8.11 (R035).
********************************************************************************
*/

/* R035 compliant: an array parameter decays to a pointer and a static array with
   internal linkage is out of scope — 8.11 only governs external-linkage arrays. */
static int scratch[4];                      //@ R207

static int first_element(const int values[], int count); //@ R207 R207
static int first_element(const int values[], int count) //@ R207 R207
{
    return (count > 0) ? values[0] : scratch[0];
}
