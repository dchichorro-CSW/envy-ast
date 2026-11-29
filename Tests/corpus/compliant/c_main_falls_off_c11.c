/* R018 compliant (Rule 17.4): main reaching the end of its body under C11, which the
   exception covers as it covers C99. */
extern void work(void);              //@ R088

int main(void)
{
    work();
}
