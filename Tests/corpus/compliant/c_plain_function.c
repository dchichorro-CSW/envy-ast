/* R032 compliant: an ordinary (non-inline) function needs no static; 8.10 only
   constrains inline functions. */
static int add(int a, int b);               //@ R207 R207 R207
static int add(int a, int b)                //@ R207 R207 R207
{
    return a + b;
}
