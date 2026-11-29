/* R033 non-compliant: RED's implicit value 0 collides with the explicit GREEN = 0. */
enum Color
{
    RED,          //@ R033
    GREEN = 0,
    BLUE
};
