/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_sizeof_no_side_effect.c
* Description: Compliant case for MISRA C:2025 Rule 13.6 (R121).
********************************************************************************
*/

/* R121 compliant: the operand of sizeof names an object or a type and computes
   nothing. Reading a volatile object is the rule's stated exception — the operand
   is not evaluated, so the read does not happen and nothing is lost.

   An arithmetic expression in the operand is fine too, as long as it carries no
   side effect: it is only ever a way of naming a type. A variable-length array
   whose size expression is a plain variable is likewise clean for this rule — the
   size is read, but reading is not a side effect — though naming the type at all is
   Rule 18.8's concern, which reports it. */
static volatile int reg;                    //@ R207

static unsigned long long measure(int j, const int *p, int n); //@ R207 R207 R207 R207
static unsigned long long measure(int j, const int *p, int n) //@ R207 R207 R207 R207
{
    unsigned long long s;                   //@ R207

    s = sizeof(j);
    s += sizeof(int);
    s += sizeof(reg);
    s += sizeof(p[0]);
    s += sizeof(j + n);
    s += sizeof(int[n]);                    //@ R129

    return s;
}
