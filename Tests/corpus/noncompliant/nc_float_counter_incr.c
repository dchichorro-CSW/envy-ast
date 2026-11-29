/* R027 non-compliant: a float loop counter updated with ++. */
static void iterate(void);
static void iterate(void)
{
    float f;
    for (f = 0.0f; f < 10.0f; f++)   //@ R027
    {
    }
}
