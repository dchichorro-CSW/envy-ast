/* R031 non-compliant: a local pointer declared with the restrict qualifier. */
static int first_element(int *data);        //@ R207 R207
static int first_element(int *data)         //@ R207 R207
{
    int *restrict p = data;   //@ R031 R086 R207
    return p[0];
}
