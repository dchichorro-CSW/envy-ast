/* R032 non-compliant: an inline function with external linkage (no static). */
inline int square(int x);   //@ R032 R088 R207 R207
inline int square(int x)   //@ R032 R207 R207
{
    return x * x;
}
