/* R033 non-compliant: B's implicit value 1 collides with the explicit C = 1. */
enum
{
    A,
    B,            //@ R033
    C = 1
};
