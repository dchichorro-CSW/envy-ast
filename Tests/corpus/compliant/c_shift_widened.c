/* R044 compliant: casting the byte to a wider type before shifting makes the
   shift amount lie within the widened operand — the recommended fix. */
static unsigned long widen_byte(unsigned char b); //@ R207 R207
static unsigned long widen_byte(unsigned char b) //@ R207 R207
{
    return (unsigned long)b << 16;
}
