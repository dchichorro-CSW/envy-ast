/* R157 non-compliant: includes and uses the time and date facilities, which
   Rule 21.10 forbids. */
#include <time.h>            //@ R157

static long seconds_now(void);              //@ R207
static long seconds_now(void)               //@ R207
{
    return (long)time(0);    //@ R157 R111
}

static long processor_ticks(void);          //@ R207
static long processor_ticks(void)           //@ R207
{
    return (long)clock();    //@ R157
}

static double interval(long later, long earlier); //@ R207 R207
static double interval(long later, long earlier) //@ R207 R207
{
    return difftime((time_t)later, (time_t)earlier);   //@ R157
}
