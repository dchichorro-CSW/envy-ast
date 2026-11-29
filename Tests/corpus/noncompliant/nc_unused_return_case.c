/* R020 non-compliant: a non-void return value discarded inside a switch case
   (its parent is the case label, not a compound statement). */
static int calc(int x);                     //@ R207 R207
static void run(int x);                     //@ R207
static void run(int x)                      //@ R207
{
    switch (x)
    {
        case 1:
            calc(x);   //@ R020
            break;
        default:
            break;
    }
}
