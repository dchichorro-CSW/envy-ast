/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unused_parameter.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.7 (R057).
********************************************************************************
*/

/* R057 non-compliant: a parameter the body never reads. Either the implementation
   has drifted from the interface, or the interface asks callers for something it
   does not use — both are worth a second look. */
static int scale(int value, int factor);    //@ R207 R207 R207
static int scale(int value, int factor)   //@ R057 R207 R207 R207
{
    return value + value;
}

/* A callback that ignores the context it is handed: the signature is fixed by the
   interface, so the parameter is unavoidable — which is exactly the case the rule
   asks to be reconsidered rather than silently accepted. */
static void on_event(int code, void *context); //@ R207
static void on_event(int code, void *context)   //@ R057 R086 R207
{
    if (code != 0)
    {
        return;
    }
}
