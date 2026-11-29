/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unterminated_array_read.c
* Description: Compliant case for MISRA C:2025 Rule 21.17 (R164).
********************************************************************************
*/

/* R164 (21.17) compliant: the array has room for its terminator, or something in the
   function may have given it one -- an element written, the array passed to a function that
   may fill it, directly or through a pointer that can write. strchr is not asked: it may stop
   inside the array, and which it does depends on the characters. (Two cases here until the
   review of 2026-10-16 -- a pointer to const that nothing writes through, and a block-scope
   static array nothing writes -- were certain over-reads, and are gone. Neither is reported,
   since the claim ends at any mention of the array that is not a read and a static array is
   not asked, but neither is compliant either.)

   R098 (10.3) rides along where a character constant meets an int parameter. */

#include <stdint.h>
#include <string.h>

static void fill_text(char* text);

static size_t room_for_the_terminator(void);
static size_t room_for_the_terminator(void)
{
    char word[5] = "four";

    return strlen(word);
}

static size_t size_left_to_the_literal(void);
static size_t size_left_to_the_literal(void)
{
    char word[] = "four";

    return strlen(word);
}

static size_t terminator_written(void);
static size_t terminator_written(void)
{
    char word[4] = "four";

    word[3] = '\0';

    return strlen(word);
}

static size_t filled_by_a_function(void);
static size_t filled_by_a_function(void)
{
    char word[4] = "four";

    fill_text(word);

    return strlen(word);
}

static size_t filled_through_a_pointer(void);
static size_t filled_through_a_pointer(void)
{
    char  word[4] = "four";
    char* cursor  = word;

    fill_text(cursor);

    return strlen(word);
}

static const char* searched_for_a_character(void);
static const char* searched_for_a_character(void)
{
    const char word[4] = "four";

    return strchr(word, (int32_t)'o');
}
