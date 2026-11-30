/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_loops.c
* Description: Compliant case for MISRA C:2025 Rule 15.6 (R001).
********************************************************************************
*/

/* R001 compliant: for, while and do bodies are brace-enclosed blocks. */
static int work(int n);                     //@ R207 R207
static int work(int n)                      //@ R207 R207
{
    int s = 0;                              //@ R207
    int m = n;                              //@ R207
    for (int i = 0; i < m; i = i + 1)       //@ R207
    {
        s = s + i;
    }
    while (m > 0)
    {
        s = s + m;
        m = m - 1;
    }
    do
    {
        s = s - 1;
    } while (s > 0);
    return s;
}
