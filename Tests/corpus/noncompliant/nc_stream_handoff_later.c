/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stream_handoff_later.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) non-compliant: the call of the project that ends the read-only claim is
   written after the write, outside every loop the write is in and in a function with no
   label, so it cannot have run when the write is made -- in a branch taken afterwards, in
   a later clause of the same switch, or in a loop that follows the write. A call sizeof
   names is never made, so wherever it is written it ends nothing; Rule 13.6 (R121)
   reports the call there.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call too. */

#include <stdint.h>
#include <stdio.h>

static void reopen_for_update(FILE* stream);
static void reopen_for_update(FILE* stream)
{
    (void)freopen("data.txt", "r+", stream);    //@ R153
}

static size_t stream_state(FILE* stream);
static size_t stream_state(FILE* stream)
{
    reopen_for_update(stream);

    return (size_t)ferror(stream);              //@ R153
}

static void handed_on_in_a_later_branch(int32_t update);
static void handed_on_in_a_later_branch(int32_t update)
{
    FILE* in = fopen("data.txt", "r");          //@ R153

    (void)fputs("x", in);                       //@ R153 R177
    if (update != 0)
    {
        reopen_for_update(in);
    }
    (void)fclose(in);                           //@ R153
}

static void handed_on_in_a_later_clause(int32_t mode);
static void handed_on_in_a_later_clause(int32_t mode)
{
    FILE* in = fopen("data.txt", "rb");         //@ R153

    switch (mode)
    {
        case 0:
            (void)fputc((int32_t)'x', in);      //@ R153 R177
            break;
        default:
            reopen_for_update(in);
            break;
    }
    (void)fclose(in);                           //@ R153
}

static void handed_on_in_a_later_loop(void);
static void handed_on_in_a_later_loop(void)
{
    FILE*    in   = fopen("data.txt", "r");     //@ R153
    uint32_t pass = 0U;

    (void)fwrite("abc", 1U, 3U, in);            //@ R153 R177
    for (pass = 0U; pass < 2U; ++pass)
    {
        reopen_for_update(in);
    }
    (void)fclose(in);                           //@ R153
}

static size_t named_in_sizeof(void);
static size_t named_in_sizeof(void)
{
    FILE*        in   = fopen("data.txt", "r"); //@ R153
    const size_t size = sizeof(stream_state(in)); //@ R121

    (void)fputs("x", in);                       //@ R153 R177
    (void)fclose(in);                           //@ R153

    return size;
}
