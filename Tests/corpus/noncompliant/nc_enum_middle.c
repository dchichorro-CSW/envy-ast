/* R033 non-compliant: Q's implicit value 3 collides with the explicit R_VAL = 3. */
enum
{
    P = 2,
    Q,            //@ R033
    R_VAL = 3
};
