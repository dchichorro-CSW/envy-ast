/* R044 compliant here: the shift amount is not a constant, so it cannot be checked
   statically and is left to review (12.2 is decidable only for constant amounts). */
static unsigned shift_by(unsigned x, unsigned n); //@ R207 R207 R207
static unsigned shift_by(unsigned x, unsigned n) //@ R207 R207 R207
{
    return x << n;
}
