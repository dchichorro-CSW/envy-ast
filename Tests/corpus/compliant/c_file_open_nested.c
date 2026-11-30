/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_file_open_nested.c
* Description: Compliant case for MISRA C:2025 Rule 22.3 (R176).
********************************************************************************
*/

/* R176 (22.3) compliant: an open inside a branch of the block, where the stream the block
   opened first is not open on the way in. A branch taken only when that first open failed --
   'if ( f == NULL )', 'if ( !f )', the else of 'if ( f != NULL )' -- is where a file is
   created when it could not be opened for update, and nothing is open there. A stream the
   statement closes on some path is not carried into it at all, and an open behind a case
   label or a label is reached from where the first open never happened.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call; this file
   is compliant with 22.3, which is what it is here to show. */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

static void open_or_create(void);
static void open_or_create(void)
{
    FILE* f = fopen("store.bin", "r+b");        //@ R153

    if (f == NULL)
    {
        f = fopen("store.bin", "w+b");          //@ R153
    }

    if (f != NULL)
    {
        (void)fclose(f);                        //@ R153
    }
}

static void open_or_create_negated(void);
static void open_or_create_negated(void)
{
    FILE* f = fopen("store.bin", "r+");         //@ R153

    if (!f)                                     //@ R113
    {
        f = fopen("store.bin", "w+");           //@ R153
    }

    if (f != NULL)
    {
        (void)fclose(f);                        //@ R153
    }
}

static void created_in_the_else(void);
static void created_in_the_else(void)
{
    FILE* f = fopen("store.bin", "r+");         //@ R153

    if (f != NULL)
    {
        (void)fclose(f);                        //@ R153
    }
    else
    {
        FILE* g = fopen("store.bin", "w");      //@ R153

        (void)fclose(g);                        //@ R153
    }
}

static void closed_before_the_reopen(int32_t again);
static void closed_before_the_reopen(int32_t again)
{
    FILE* f = fopen("store.bin", "w");          //@ R153

    if (again != 0)
    {
        (void)fclose(f);                        //@ R153
        f = fopen("store.bin", "r");            //@ R153
    }

    (void)fclose(f);                            //@ R153
}

static void two_cases_two_streams(int32_t mode);
static void two_cases_two_streams(int32_t mode)
{
    FILE*   f     = NULL;
    FILE*   g     = NULL;
    int32_t count = 0;

    switch (mode)
    {
    case 1:
        count = 1;
        f     = fopen("store.bin", "w");        //@ R153
        break;
    case 2:
        g = fopen("store.bin", "r");            //@ R153
        break;
    default:
        break;
    }

    if (f != NULL)
    {
        (void)fclose(f);                        //@ R153
    }

    if (g != NULL)
    {
        (void)fclose(g);                        //@ R153
    }

    (void)count;
}

/* Two readers, nested: reading a file twice is permitted. */
static void two_readers_nested(int32_t again);
static void two_readers_nested(int32_t again)
{
    FILE* f = fopen("store.bin", "r");          //@ R153

    if (again != 0)
    {
        FILE* g = fopen("store.bin", "rb");     //@ R153

        (void)fclose(g);                        //@ R153
    }

    (void)fclose(f);                            //@ R153
}

/* The writer is opened on one path and the reader on another: the return ends the first,
   and the label is reached only by the goto, before anything was opened. Read in order, the
   block put the two side by side, and this was reported until 2026-10-16. */
static int32_t write_unless_rereading(int32_t reread_only, FILE** kept);
static int32_t write_unless_rereading(int32_t reread_only, FILE** kept)
{
    FILE*   g     = NULL;
    int32_t found = 0;

    if (reread_only != 0)
    {
        goto reread;                            //@ R002
    }

    *kept = fopen("store.bin", "w");            //@ R153
    return 0;

reread:
    found = 1;
    g     = fopen("store.bin", "r");            //@ R153
    (void)fclose(g);                            //@ R153
    return found;
}

/* A stream an earlier statement of the block may have let go of is not carried into a later
   branch: closed inside an if, closed by a macro, handed to a function of the project, given
   away by its address, given a new value by a call. And a null test that is one conjunct of
   '&&', or one disjunct of '||', still says which arm runs when the first open failed. The
   review of 2026-10-16 found every one of these reported. */
#define CLOSE_STREAM(stream) \
    do                       \
    {                        \
        (void)fclose(stream); \
        (stream) = NULL;     \
    } while (false)

static void consume_and_close(FILE* stream);
static void close_through(FILE** stream);
static FILE* reopen_for_update(FILE* stream);

static void load_then_save(int32_t dirty);
static void load_then_save(int32_t dirty)
{
    FILE* in = fopen("settings.cfg", "r");      //@ R153

    if (in != NULL)
    {
        (void)fgetc(in);                        //@ R153
        (void)fclose(in);                       //@ R153
    }

    if (dirty != 0)
    {
        FILE* out = fopen("settings.cfg", "w"); //@ R153

        (void)fclose(out);                      //@ R153
    }
}

static void closed_by_a_macro_then_saved(int32_t dirty);
static void closed_by_a_macro_then_saved(int32_t dirty)
{
    FILE* in = fopen("settings.cfg", "r");      //@ R153

    CLOSE_STREAM(in);                           //@ R153

    if (dirty != 0)
    {
        FILE* out = fopen("settings.cfg", "w"); //@ R153

        (void)fclose(out);                      //@ R153
    }
}

static void handed_on_then_saved(int32_t dirty);
static void handed_on_then_saved(int32_t dirty)
{
    FILE* in = fopen("settings.cfg", "r");      //@ R153

    consume_and_close(in);

    if (dirty != 0)
    {
        FILE* out = fopen("settings.cfg", "w"); //@ R153

        (void)fclose(out);                      //@ R153
    }
}

static void given_away_by_address_then_saved(int32_t dirty);
static void given_away_by_address_then_saved(int32_t dirty)
{
    FILE* in = fopen("settings.cfg", "r");      //@ R153

    close_through(&in);

    if (dirty != 0)
    {
        FILE* out = fopen("settings.cfg", "w"); //@ R153

        (void)fclose(out);                      //@ R153
    }
}

static void reassigned_then_saved(int32_t dirty);
static void reassigned_then_saved(int32_t dirty)
{
    FILE* in = fopen("settings.cfg", "r");      //@ R153

    in = reopen_for_update(in);

    if (dirty != 0)
    {
        FILE* out = fopen("settings.cfg", "a"); //@ R153

        (void)fclose(out);                      //@ R153
    }

    (void)fclose(in);                           //@ R153
}

static void created_when_missing_and_wanted(int32_t create);
static void created_when_missing_and_wanted(int32_t create)
{
    FILE* f = fopen("store.bin", "r+b");        //@ R153

    if ((f == NULL) && (create != 0))
    {
        f = fopen("store.bin", "w+b");          //@ R153
    }

    if (f != NULL)
    {
        (void)fclose(f);                        //@ R153
    }
}

static int32_t created_in_the_else_of_an_or(int32_t keep);
static int32_t created_in_the_else_of_an_or(int32_t keep)
{
    FILE*   f    = fopen("store.bin", "r+");    //@ R153
    int32_t kept = 0;

    if ((f != NULL) || (keep != 0))
    {
        kept = 1;
    }
    else
    {
        f = fopen("store.bin", "w+");           //@ R153
    }

    if (f != NULL)
    {
        (void)fclose(f);                        //@ R153
    }

    return kept;
}

static void created_when_not_opened(void);
static void created_when_not_opened(void)
{
    FILE* f = fopen("store.bin", "r+");         //@ R153

    if (!(f != NULL))
    {
        f = fopen("store.bin", "w+");           //@ R153
    }

    if (f != NULL)
    {
        (void)fclose(f);                        //@ R153
    }
}
