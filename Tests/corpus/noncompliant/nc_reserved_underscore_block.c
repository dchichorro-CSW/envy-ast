/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_reserved_underscore_block.c
* Description: Non-compliant case for MISRA C:2025 Rule 5.10 (R072).
********************************************************************************
*/

/* R072 (Rule 5.10) non-compliant: names beginning with an underscore declared in a
   block -- an object, a block-scope static, a tag, an enumeration constant and a label.
   The C Standard reserves '_' and a lower-case letter at file scope only; MISRA C:2025
   states the case with no scope, and the user decided for MISRA's reading on
   2026-10-17. The goto is Rule 15.1's (R002), and gives the label a jump. */
#include <stdint.h>

static int32_t block_names(int32_t value);
static int32_t block_names(int32_t value)
{
    int32_t        _count = value;          //@ R072
    static int32_t _calls = 0;              //@ R072
    struct _pair                            //@ R072
    {
        int32_t first;
    } pair = { 1 };
    enum { _ready = 2 } state = _ready;     //@ R072

    _calls++;
    if (_count > 0)
    {
        goto _done;                         //@ R002
    }
    _count = 0;
_done:                                      //@ R072
    return _count + _calls + pair.first + (int32_t)state;
}
