/* R034 compliant: prototype form with every parameter named, in both the
   declaration and the definition. */
static int scale(int factor, int value);    //@ R207 R207 R207

static int scale(int factor, int value)     //@ R207 R207 R207
{
    return factor * value;
}
