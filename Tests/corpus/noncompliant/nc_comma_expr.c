/* R045 non-compliant: the comma operator sequences two expressions, discarding
   the first. */
static void log_event(void);

static int pick(int b);                     //@ R207 R207
static int pick(int b)                      //@ R207 R207
{
    return (log_event(), b);   //@ R045
}
