/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_generic_pointer_match.c
* Description: Compliant case for MISRA C:2025 Rule 23.5 (R198).
********************************************************************************
*/

/* R198 compliant: a pointer that matches an association exactly, and a pointer
   whose qualified form is listed alongside the plain one — so nothing falls
   through to the default unexpectedly.

   R199 compliant: controlling expressions whose essential type is the type the
   language gives them. The integer constant is the rule's own exception, being
   neither a character constant nor essentially Boolean. */
#define PICK_POINTER(p) _Generic((p),           \
                                 int *: 1,      \
                                 const int *: 2,\
                                 default: 0)

#define PICK_VALUE(x) _Generic((x), int: 1, long: 2, default: 0)

struct Frame
{
    int width;                              //@ R207
};

static int route(int *writable, const int *readable); //@ R207 R207 R207
static int route(int *writable, const int *readable) //@ R207 R207 R207
{
    /* 'writable' has to stay unqualified: PICK_POINTER exists to tell it from
       'readable'. Writing through it is what makes that conformant with Rule 8.13. */
    *writable = 0;

    return PICK_POINTER(writable) + PICK_POINTER(readable);
}

/* A pointer the language would refuse to convert to any listed type is a plain
   mismatch, which is exactly what the default association is there to catch — so
   Rule 23.5 does not apply and this must not be flagged. */
static int unrelated(struct Frame *frame);  //@ R207
static int unrelated(struct Frame *frame)   //@ R207
{
    frame->width = 0;

    return PICK_POINTER(frame);
}

static int weigh(int count, long span);     //@ R207 R207 R207
static int weigh(int count, long span)      //@ R207 R207 R207
{
    return PICK_VALUE(count) + PICK_VALUE(span) + PICK_VALUE(7);
}
