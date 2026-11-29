/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_proto_named.c
* Description: Compliant case for MISRA C:2025 Rule 8.2 (R034).
********************************************************************************
*/

/* R034 compliant: prototype form with every parameter named, in both the
   declaration and the definition. */
static int scale(int factor, int value);    //@ R207 R207 R207

static int scale(int factor, int value)     //@ R207 R207 R207
{
    return factor * value;
}
