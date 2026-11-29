/* R005 non-compliant: two breaks terminate the same loop. */
static int scan(int n, int limit);          //@ R207 R207 R207
static int scan(int n, int limit)           //@ R207 R207 R207
{
    int i = 0;                              //@ R207
    int hit = -1;                           //@ R207
    for (i = 0; i < n; i = i + 1) //@ R005
    {
        if (i == limit)
        {
            hit = i;
            break;
        }
        if (i > 100)
        {
            break;
        }
    }
    return hit;
}
