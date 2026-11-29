/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_init_each_once.c
* Description: Compliant case for MISRA C:2025 Rule 9.4 (R092).
********************************************************************************
*/

/* R092 compliant: every element is given a value exactly once, whether the values
   are listed by position, by designator, or by a designator that then lets the
   positional run continue from where it left off. */
struct Sample
{
    int first;                              //@ R207
    int second;                             //@ R207
};

static int g_positional[4] = { 1, 2, 3, 4 }; //@ R207
static int g_designated[4] = { [0] = 1, [1] = 2, [2] = 3, [3] = 4 }; //@ R207
static int g_out_of_order[4] = { [3] = 4, [1] = 2 }; //@ R207

/* A designator followed by positional values, each landing on a fresh element. */
static int g_resumed[4] = { [0] = 1, 2, 3, 4 }; //@ R207

static struct Sample g_members = { .first = 1, .second = 2 };
static struct Sample g_by_position = { 1, 2 };

static int total(void);                     //@ R207
static int total(void)                      //@ R207
{
    return g_positional[0] + g_designated[1] + g_out_of_order[3] + g_resumed[2] +
           g_members.first + g_by_position.second;
}
