/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ess_char_increment.c
* Description: Compliant case for MISRA C:2025 Rule 10.1 (R096).
********************************************************************************
*/

/* R096 (10.1) compliant: a character stepped with ++ or --. The table's row for the
   increment and decrement operators restricts a Boolean, an enumeration and a complex
   value and leaves the character column empty: stepping a character is the `c + 1` that
   Rule 10.2 permits. Until 2026-10-16 `c++` was reported while `c += 1` and `c = c + 1`
   were not -- one operation, three spellings. */
#include <stdint.h>

struct tagged
{
    char tag;
};

static char step(char letter, char* text, struct tagged* item);
static char step(char letter, char* text, struct tagged* item)
{
    char next = letter;

    next++;
    ++next;
    next--;
    --next;
    text[2]++;
    item->tag--;

    return next;
}

static char use(void);
static char use(void)
{
    char          text[4] = { 'a', 'b', 'c', '\0' };
    struct tagged item    = { 'x' };

    return step('a', text, &item);
}
