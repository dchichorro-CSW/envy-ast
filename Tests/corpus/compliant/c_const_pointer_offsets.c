/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_const_pointer_offsets.c
* Description: Compliant case for MISRA C:2025 Rule 8.13 (R086).
********************************************************************************
*/

/* R086 (8.13) compliant: pointers that ARE written through, at an offset or after being
   moved -- so none of them may point at a const-qualified type. 'p + 1', '1 + p',
   'p - 1', '&p->member', 'p++' and the right operand of a comma are all the pointer p by
   another spelling, and where they land decides, exactly as for p. Until 2026-10-16 the
   walk stopped at each of them and called it a read. A pointer whose new value is
   copied on by an assignment's result is copied, too. */
#include <stdint.h>
#include <string.h>

struct record
{
    int32_t value;
    int32_t count;
    char    name[8];
};

static int32_t* g_kept;

static void at_offset(int32_t* p, int32_t* q, int32_t* r)
{
    *(p + 1) = 0;                                   //@ R125
    *(1 + q) = 0;                                   //@ R125
    *(r - 1) = 0;                                   //@ R125
}

static void through_copies(int32_t* p, uint8_t* bytes, size_t count)
{
    int32_t* next = p + 2;                          //@ R125

    *next = 0;
    (void)memset(bytes + 1, 0, count);              //@ R125
}

static void through_members(struct record* rows, int32_t index, struct record* one)
{
    int32_t* field = &one->count;

    (rows + index)->value = 1;                      //@ R125
    *field = 2;
}

static void after_moving(int32_t* p, char* text, int32_t* q, int32_t k)
{
    *p++ = 0;                                       //@ R021 R118
    *--text = 'x';                                  //@ R021 R118
    *(k, q) = 0;                                    //@ R045
}

static void member_arrays(struct record* named, struct record* filled, size_t count)
{
    char* first = named->name;

    *first = 'a';
    (void)memset(filled->name, 0, count);
}

static void chained(int32_t* p, int32_t* source)
{
    g_kept = p = source;                            //@ R021 R119
    *g_kept = 0;
}

static void offsets(int32_t* values, uint8_t* bytes, struct record* rows, char* text);
static void offsets(int32_t* values, uint8_t* bytes, struct record* rows, char* text)
{
    at_offset(values, values, values + 1);          //@ R125
    through_copies(values, bytes, 2U);
    through_members(rows, 1, rows);
    after_moving(values, text + 1, values, 0);      //@ R125
    chained(values, values);
    member_arrays(rows, rows, 2U);
}
