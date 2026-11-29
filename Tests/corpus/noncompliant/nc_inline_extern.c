/* R032 non-compliant: 'extern inline' still lacks the static storage class. */
extern inline int cube(int x);   //@ R032 R088 R207 R207
extern inline int cube(int x)   //@ R032 R207 R207
{
    return x * x * x;
}
