/* R002 compliant, false-positive guard: "goto" appears only in a string. */
static const char* describe(int mode);      //@ R207
static const char* describe(int mode)       //@ R207
{
    return (mode == 0) ? "no goto used" : "structured only";
}
