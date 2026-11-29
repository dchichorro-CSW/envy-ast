/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ordinary_identifiers.c
* Description: Compliant case for MISRA C:2025 Rule 5.10 (R072).
********************************************************************************
*/

/* R072 compliant: ordinary names, and the case the rule deliberately leaves alone.

   The identifiers the Standard's library clause defines are reserved at file scope only
   — a local variable named 'free' shadows the library function but does not reuse a
   reserved name, which is the standard's own distinction. A member and a block-scope
   object named with a leading underscore were here until 2026-10-17, when the user took
   MISRA's reading of the underscore case, which has no scope; they are reported now
   (nc_reserved_underscore_members.c, nc_reserved_underscore_block.c). */
struct Buffer
{
    int length;                             //@ R207
    int capacity;                           //@ R207
};

static int combine(int rand, int system);   //@ R207 R207 R207
static int combine(int rand, int system)    //@ R207 R207 R207
{
    int free   = rand + system;             //@ R207
    int count  = 1;                         //@ R207

    return free + count;
}

static int measure(const struct Buffer *buffer); //@ R207
static int measure(const struct Buffer *buffer) //@ R207
{
    return buffer->length + buffer->capacity;
}
