/* R007 non-compliant: an else-if lookup with no terminating else. */
static int weight(int kind);                //@ R207 R207
static int weight(int kind)   //@ R207 R207
{
    if (kind == 1) //@ R007
    {
        return 10;
    }
    else if (kind == 2)
    {
        return 20;
    }
    return 0;
}
