/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_resource_lost.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.1 (R174).
********************************************************************************
*/

/* R174 (22.1) non-compliant: a resource taken from the library and lost. Four shapes the rule
   did not see until 2026-10-16: an acquisition behind an explicit conversion; a result
   dropped where it is taken, or only compared and then dropped; a stream given to its
   variable by an assignment rather than a declaration; and a variable given a new value
   while it still holds the resource the block took a few lines up.

   R150 (21.3) and R153 (21.6) ride along on every call -- those rules forbid the
   allocation and input/output functions outright, and this rule is about them. */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void allocated_behind_a_cast(void);
static void allocated_behind_a_cast(void)
{
    uint8_t* block = (uint8_t*)malloc(16U);     //@ R150 R174

    if (block != NULL)
    {
        (void)memset(block, 0, 16U);
    }
}

static void allocation_dropped(void);
static void allocation_dropped(void)
{
    (void)calloc(4U, 8U);                       //@ R150 R174
}

static int32_t opened_only_to_test(void);
static int32_t opened_only_to_test(void)
{
    return (fopen("present.cfg", "r") != NULL) ? 1 : 0; //@ R153 R174
}

static void opened_by_assignment(void);
static void opened_by_assignment(void)
{
    FILE* log;

    log = fopen("run.log", "a");                //@ R153 R174

    (void)fputs("started", log);                //@ R153
}

/* The first stream is lost when the second is opened into the same variable. */
static void reopened_into_the_same_variable(void);
static void reopened_into_the_same_variable(void)
{
    FILE* log;

    log = fopen("first.log", "w");              //@ R153
    (void)fputs("one", log);                    //@ R153
    log = fopen("second.log", "w");             //@ R153 R174
    (void)fputs("two", log);                    //@ R153
    (void)fclose(log);                          //@ R153
}

/* NULL is a new value too: the block is out of reach once it is stored. */
static void cleared_without_freeing(int32_t keep);
static void cleared_without_freeing(int32_t keep)
{
    char* text = malloc(8U);                    //@ R150

    text = NULL;                                //@ R174

    if (keep != 0)
    {
        text = malloc(4U);                      //@ R150
    }

    free(text);                                 //@ R150
}

static void cleared_by_a_cast(void);
static void cleared_by_a_cast(void)
{
    void* raw = (void*)calloc(2U, 4U);          //@ R150 R174

    if (raw != NULL)
    {
        (void)memset(raw, 0, 8U);
    }
}

static void grown_from_nothing(void);
static void grown_from_nothing(void)
{
    char* text = (char*)realloc(NULL, 8U);      //@ R150 R174

    if (text != NULL)
    {
        text[0] = 'a';
    }
}

static void allocation_dropped_without_a_cast(void);
static void allocation_dropped_without_a_cast(void)
{
    malloc(8U);                                 //@ R150 R174 R020
}

static void allocated_by_assignment(void);
static void allocated_by_assignment(void)
{
    uint8_t* block;

    block = malloc(16U);                        //@ R150 R174

    if (block != NULL)
    {
        block[0] = 1U;
    }
}

static void allocated_by_assignment_behind_a_cast(void);
static void allocated_by_assignment_behind_a_cast(void)
{
    uint8_t* block;

    block = (uint8_t*)calloc(4U, 4U);           //@ R150 R174

    if (block != NULL)
    {
        block[0] = 1U;
    }
}

/* Another pointer's value is a new value too. */
static void pointed_elsewhere(uint8_t* other);
static void pointed_elsewhere(uint8_t* other)
{
    uint8_t* block = malloc(16U);               //@ R150

    block[0] = 1U;
    block    = other;                           //@ R174
    block[1] = 2U;
    free(block);                                //@ R150
}
