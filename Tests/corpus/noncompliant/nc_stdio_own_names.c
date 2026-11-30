/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdio_own_names.c
* Description: Compliant case for MISRA C:2025 Rule 21.6 (R153).
********************************************************************************
*/

/* R153 compliant: a project's own functions that reuse the names of the library's
   I/O functions are not those functions, and must not be reported. The reference
   has to resolve to the real library function before any chapter-21 rule fires —
   a declaration whose signature or linkage differs is a different function, even
   for a name the compiler otherwise knows as a builtin.

   Same case as c_stdlib_user_free.c, and the reason a name match alone is never
   enough to report.
   Rule 5.10 flags these declarations, which is why this fixture is not in
   compliant/: reusing a file-scope identifier the Standard's library clause defines
   is forbidden outright — the standard's own example is declaring memcpy by hand.
   The two rules are both right and say different things: chapter 21 asks whether
   the *library* function is being used (it is not), and chapter 5 asks whether a
   reserved *name* is being declared (it is). */
typedef struct
{
    unsigned char bytes[64];                //@ R207
    unsigned int  used;                     //@ R207
} Buffer;

static int printf(const Buffer* buffer)   //@ R072 R207
{
    return (int)buffer->used;
}

static unsigned int fread(Buffer* buffer, unsigned int count)   //@ R072 R207 R207
{
    unsigned int taken = count;             //@ R207

    if (taken > buffer->used)
    {
        taken = buffer->used;
    }

    buffer->used = buffer->used - taken;

    return taken;
}

static unsigned int drain(Buffer* buffer);  //@ R207
static unsigned int drain(Buffer* buffer)   //@ R207
{
    unsigned int taken = fread(buffer, 8U); //@ R207

    return taken + (unsigned int)printf(buffer);
}
