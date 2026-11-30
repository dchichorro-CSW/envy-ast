/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_locale_string_write.c
* Description: Compliant case for MISRA C:2025 Rule 21.19 (R166).
********************************************************************************
*/

/* R166 (21.19) compliant: the locale structure is the program's own, or a pointer that is
   sometimes pointed at the program's own, so what it points at is the program's to change;
   the library's strings are only read; and a copy is changed instead of the original. Where a
   structure came from is asked, never assumed from its type. */

#include <locale.h>
#include <stdint.h>
#include <string.h>

static char g_grouping[4] = "\3";

static void write_through_the_programs_own(void);
static void write_through_the_programs_own(void)
{
    struct lconv mine;

    mine.grouping    = g_grouping;
    mine.grouping[1] = '\0';
}

static void pointer_sometimes_the_programs_own(int32_t use_library);
static void pointer_sometimes_the_programs_own(int32_t use_library)
{
    struct lconv        mine;
    const struct lconv* numbers = &mine;

    mine.grouping = g_grouping;

    if (use_library != 0)
    {
        numbers = localeconv();
    }

    numbers->grouping[0] = '\2';
}

static char read_the_point(void);
static char read_the_point(void)
{
    const struct lconv* numbers = localeconv();

    return numbers->decimal_point[0];
}

static void changed_a_copy(void);
static void changed_a_copy(void)
{
    char                copy[8] = { 0 };
    const struct lconv* numbers = localeconv();

    (void)strncpy(copy, numbers->decimal_point, sizeof(copy) - 1U);
    copy[0] = ',';
}
