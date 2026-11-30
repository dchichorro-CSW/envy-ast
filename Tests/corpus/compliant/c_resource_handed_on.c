/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_resource_handed_on.c
* Description: Compliant case for MISRA C:2025 Rule 22.1 (R174).
********************************************************************************
*/

/* R174 (22.1) compliant: every resource here is released, or leaves the function by a route
   the rule's classifier now follows. A library function that hands its argument back --
   memcpy, strcpy, fgets -- lets the block out when its result is kept or returned, and one
   that keeps the pointer -- thrd_create's argument, setvbuf's buffer -- takes it over. Both
   were reported as leaks until 2026-10-16. An element's or a dereference's address handed
   to free is the block itself.

   R150 (21.3) and R153 (21.6) ride along on every call -- those rules forbid the
   allocation and input/output functions outright. */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <threads.h>

static char*  g_line;
static thrd_t g_thread;

static int32_t worker(void* argument);
static int32_t worker(void* argument)
{
    free(argument);                             //@ R150

    return 0;
}

static char* duplicate(const char* text, size_t length);
static char* duplicate(const char* text, size_t length)
{
    char* copy = malloc(length);                //@ R150

    return memcpy(copy, text, length);          //@ R108
}

static char* duplicate_string(const char* text);
static char* duplicate_string(const char* text)
{
    char* copy = (char*)malloc(strlen(text) + 1U); //@ R150

    return strcpy(copy, text);
}

static void read_a_line(FILE* in);
static void read_a_line(FILE* in)
{
    char* buffer = (char*)malloc(80U);          //@ R150

    g_line = fgets(buffer, 80, in);             //@ R153
}

static int32_t start_a_worker(void);
static int32_t start_a_worker(void)
{
    void* argument = malloc(8U);                //@ R150

    return (thrd_create(&g_thread, &worker, argument) == thrd_success) ? 0 : 1;
}

static void buffer_kept_by_the_stream(FILE* out);
static void buffer_kept_by_the_stream(FILE* out)
{
    char* buffer = malloc(256U);                //@ R150

    (void)setvbuf(out, buffer, _IOFBF, 256U);   //@ R153
}

static void freed_through_its_first_element(void);
static void freed_through_its_first_element(void)
{
    char* block = malloc(8U);                   //@ R150

    free(&block[0]);                            //@ R150
}

static void freed_through_a_dereference(void);
static void freed_through_a_dereference(void)
{
    char* block = malloc(8U);                   //@ R150

    free(&*block);                              //@ R150
}

/* A second file is opened only when the first could not be. */
static void fallback_file(void);
static void fallback_file(void)
{
    FILE* in = fopen("local.cfg", "r");         //@ R153

    if (in == NULL)
    {
        in = fopen("global.cfg", "r");          //@ R153
    }

    if (in != NULL)
    {
        (void)fclose(in);                       //@ R153
    }
}

/* Each pass closes what the pass before it opened. */
static void one_file_per_pass(int32_t count);
static void one_file_per_pass(int32_t count)
{
    FILE*   in   = NULL;
    int32_t pass = 0;

    for (pass = 0; pass < count; pass++)
    {
        if (in != NULL)
        {
            (void)fclose(in);                   //@ R153
        }
        in = fopen("pass.dat", "r");            //@ R153
    }

    if (in != NULL)
    {
        (void)fclose(in);                       //@ R153
    }
}

/* realloc may fail and leave the block where it was, so a dropped result is not a loss
   this rule can prove. */
static void grown_in_place(char* block);
static void grown_in_place(char* block)
{
    (void)realloc(block, 32U);                  //@ R150
}

static void keep_block(char* block);

/* An assignment whose own value goes on somewhere is not an acquisition by its variable:
   the block also reached the other variable, or the function the value was handed to. */
static char* g_spare;

static void assigned_twice_at_once(void);
static void assigned_twice_at_once(void)
{
    char* block;

    g_spare = block = malloc(8U);               //@ R150 R119
    block[0] = 'a';
}

static void assigned_and_handed_on(void);
static void assigned_and_handed_on(void)
{
    char* block;

    keep_block(block = malloc(8U));             //@ R150 R119
    block[0] = 'a';
}

static void released_after_a_cast(void);
static void released_after_a_cast(void)
{
    uint8_t* block = (uint8_t*)calloc(4U, 4U);  //@ R150

    if (block != NULL)
    {
        block[0] = 1U;
    }

    free(block);                                //@ R150
}

/* A result handed straight on is not dropped. */
static void released_where_taken(void);
static void released_where_taken(void)
{
    free(malloc(8U));                           //@ R150 R150
}

static void* allocated_for_the_caller(size_t size);
static void* allocated_for_the_caller(size_t size)
{
    return malloc(size);                        //@ R150
}

/* Released, or handed on, before the variable is given its next value. */
static void closed_before_the_next(void);
static void closed_before_the_next(void)
{
    FILE* log = fopen("first.log", "w");        //@ R153

    (void)fclose(log);                          //@ R153
    log = fopen("second.log", "w");             //@ R153
    (void)fclose(log);                          //@ R153
}

static void kept_before_the_next(void);
static void kept_before_the_next(void)
{
    char* block = malloc(8U);                   //@ R150

    keep_block(block);
    block = malloc(8U);                         //@ R150
    free(block);                                //@ R150
}
