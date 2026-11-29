/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_errno_straight_line.c
* Description: Non-compliant case for R181, R182 and R183.
********************************************************************************
*/

/* R181 (22.8), R182 (22.9) and R183 (22.10) in bodies that do mention errno -- which until
   2026-10-16 raised nothing at all, so every one of the standard's own examples passed. Read
   in order, one block at a time, each is certain: a call made before anything earlier names
   errno; a library call standing between the clearing and the call; errno cleared and never
   read; another function called between the call and its test; a call whose result could
   show the failure, thrown away untested -- or kept and never asked, in no controlling
   expression, which the batch of 2026-10-16 excused until its review; and a test whose
   nearest call is a function never required to set errno.

   The strtoll family is chosen for its int64_t result. Rule 21.7 bans atof, so R154 rides
   along on that call, and Rule 21.6 bans the stream functions, so R153 rides on those. */

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

static void report_failure(void);

static int64_t parsed_before_clearing(const char* text);
static int64_t parsed_before_clearing(const char* text)
{
    int64_t value = strtoll(text, NULL, 10);    //@ R181

    if (errno != 0)
    {
        value = 0;
    }

    return value;
}

static int64_t library_call_after_clearing(const char* text);
static int64_t library_call_after_clearing(const char* text)
{
    size_t  length = 0U;
    int64_t value  = 0;

    errno  = 0;
    length = strlen(text);
    value  = strtoll(text, NULL, 10);           //@ R181

    if ((errno != 0) || (length == 0U))
    {
        value = 0;
    }

    return value;
}

/* One clearing for two calls: the second call is not cleared for, and the first is not
   tested before the second is made. */
static int64_t two_calls_one_clearing(const char* first, const char* second);
static int64_t two_calls_one_clearing(const char* first, const char* second)
{
    int64_t a = 0;
    int64_t b = 0;

    errno = 0;
    a     = strtoll(first, NULL, 10);           //@ R182
    b     = strtoll(second, NULL, 10);          //@ R181

    if (errno != 0)
    {
        a = 0;
    }

    return a + b;
}

static uint64_t cleared_and_never_tested(const char* text);
static uint64_t cleared_and_never_tested(const char* text)
{
    errno = 0;

    return strtoull(text, NULL, 16);            //@ R182
}

static int64_t another_call_before_the_test(const char* text);
static int64_t another_call_before_the_test(const char* text)
{
    int64_t value = 0;

    errno = 0;
    value = strtoll(text, NULL, 10);            //@ R182
    report_failure();

    if (errno != 0)
    {
        value = 0;
    }

    return value;
}

/* ftell's result could show the failure, but it is thrown away. */
static void position_thrown_away(FILE* stream);
static void position_thrown_away(FILE* stream)
{
    errno = 0;
    (void)ftell(stream);                        //@ R153 R182
}

static int32_t tested_after_atof(const char* text);
static int32_t tested_after_atof(const char* text)
{
    double value = 0.0;

    errno = 0;
    value = atof(text);                         //@ R154

    if (errno != 0)                             //@ R183
    {
        value = 0.0;
    }

    errno = 0;
    value = strtod(text, NULL);

    return ((errno == 0) && (value > 0.0)) ? 1 : 0;
}

static int32_t tested_after_strlen(const char* text);
static int32_t tested_after_strlen(const char* text)
{
    size_t  length = 0U;
    int64_t value  = 0;

    errno  = 0;
    value  = strtoll(text, NULL, 10);           //@ R182
    length = strlen(text);

    return ((errno == 0) && (length > 0U) && (value > 0)) ? 1 : 0; //@ R183
}

static uint64_t parsed_before_any_mention(const char* text);
static uint64_t parsed_before_any_mention(const char* text)
{
    const uint64_t value = strtoull(text, NULL, 10); //@ R181 R182

    errno = 0;

    return value;
}

static double converted_and_then_cleared(const char* text);
static double converted_and_then_cleared(const char* text)
{
    double value = strtod(text, NULL);          //@ R181 R182

    errno = 0;

    return value;
}

/* A memory function between the clearing and the call. */
static int64_t copied_after_clearing(char* copy, const char* text);
static int64_t copied_after_clearing(char* copy, const char* text)
{
    int64_t value = 0;

    errno = 0;
    (void)memcpy(copy, text, 4U);
    value = strtoll(copy, NULL, 10);            //@ R181

    return (errno != 0) ? 0 : value;
}

static uint64_t cleared_and_dropped(const char* text);
static uint64_t cleared_and_dropped(const char* text)
{
    errno = 0;
    (void)strtoull(text, NULL, 10);             //@ R182

    return 0U;
}

static int32_t tested_after_memset(char* buffer);
static int32_t tested_after_memset(char* buffer)
{
    int64_t value = 0;

    errno = 0;
    value = strtoll(buffer, NULL, 10);          //@ R182
    (void)memset(buffer, 0, 4U);

    if (errno != 0)                             //@ R183
    {
        value = 0;
    }

    return (value > 0) ? 1 : 0;
}

/* Results that could show the failure, kept and never asked: no test of errno, and none of
   the result either. */
static void offset_kept_as_a_length(FILE* stream, int64_t* length);
static void offset_kept_as_a_length(FILE* stream, int64_t* length)
{
    int64_t offset = 0;

    errno   = 0;
    offset  = ftell(stream);                    //@ R153 R182
    *length = offset;
}

static void converted_into_a_count(char* out, wchar_t wide, size_t* count);
static void converted_into_a_count(char* out, wchar_t wide, size_t* count)
{
    size_t written = 0U;

    errno   = 0;
    written = wcrtomb(out, wide, NULL);         //@ R182
    *count += written;
}

static void position_kept_and_dropped(FILE* stream, fpos_t* position);
static void position_kept_and_dropped(FILE* stream, fpos_t* position)
{
    int32_t status = 0;

    errno  = 0;
    status = fgetpos(stream, position);         //@ R153 R182
    (void)status;
}

/* A copy put back afterwards is not a test, but one whose own value is compared is: each of
   these examines errno, and no call before it is required to have set it. */
static int32_t saved_and_tested_at_once(void);
static int32_t saved_and_tested_at_once(void)
{
    int32_t saved  = 0;
    int32_t result = 0;

    if ((saved = errno) != 0)                   //@ R183 R119
    {
        result = 1;
    }

    report_failure();
    errno = saved;

    return result;
}

static int32_t saved_and_chosen_by(void);
static int32_t saved_and_chosen_by(void)
{
    int32_t saved  = 0;
    int32_t result = 0;

    result = ((saved = errno) == ERANGE) ? 1 : 0; //@ R183 R119
    report_failure();
    errno = saved;

    return result;
}

static int32_t saved_while_it_repeats(void);
static int32_t saved_while_it_repeats(void)
{
    int32_t saved = 0;
    int32_t tries = 0;

    while (((saved = errno) == EINTR) && (tries < 3)) //@ R183 R119
    {
        tries = tries + 1;
    }

    report_failure();
    errno = saved;

    return tries;
}
