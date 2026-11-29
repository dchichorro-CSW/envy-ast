/* R131 non-compliant: an object and a parameter declared as a pointer to an array
   whose size is not a constant expression, which Rule 18.10 forbids — two such
   pointers are compatible only if the sizes are equal, and a size fixed at run time
   can never be checked. */
static int first_row(int columns, int (*table)[columns]);   //@ R131 R207 R207 R207
static int first_row(int columns, int (*table)[columns])   //@ R131 R057 R086 R207 R207 R207
{
    return (*table)[0];
}

static int scan(int columns);               //@ R207 R207
static int scan(int columns)                //@ R207 R207
{
    int (*cursor)[columns] = 0;                     //@ R131 R111 R086 R207

    return (cursor == 0) ? 0 : 1;   //@ R111
}
