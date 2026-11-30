/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stdlib_names_as_objects.c
* Description: Compliant case for MISRA C:2025 Rules 21.3, 21.21 and 21.24 (R150, R168, R171).
********************************************************************************
*/

/* R150 / R168 / R171 compliant: objects named after Standard Library functions are
   not uses of those functions — only a reference to the function itself counts. */
static int combine(int rand, int system);   //@ R207 R207 R207
static int combine(int rand, int system)    //@ R207 R207 R207
{
    int free = rand + system;               //@ R207

    return free;
}
