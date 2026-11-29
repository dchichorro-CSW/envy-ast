/* The single definition of worker. */
int worker(int x);   //@ R088 R207 R207

int worker(int x)                           //@ R207 R207
{
    return x;
}
