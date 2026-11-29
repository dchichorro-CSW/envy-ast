/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_init_shapes.c
* Description: Compliant C case: initializer shapes.
********************************************************************************
*/

/* R090 / R091 / R093 / R094 compliant: every sub-object initializer is braced, every
   array is initialized in full, sized arrays carry their designators, and designated
   and positional forms are not mixed. The exceptions the rules allow are exercised
   too: the { 0 } fill, a string literal initialising an array, and a sparse list made
   entirely of designators. */
struct Point
{
    int x;                                  //@ R207
    int y;                                  //@ R207
};

struct Outer
{
    struct Point corner;
    int          weight;                    //@ R207
};

static int g_grid[2][2] = { { 1, 2 }, { 3, 4 } }; //@ R207

static struct Point g_points[2] = { { 1, 2 }, { 3, 4 } };

static struct Outer g_outer = { { 1, 2 }, 3 };

static int g_full[4] = { 1, 2, 3, 4 };      //@ R207

static int g_zeroed[4] = { 0 };             //@ R207

static struct Outer g_outer_zeroed = { 0 };

static int g_sparse[4] = { [2] = 7 };       //@ R207

static struct Outer g_designated = { .corner.x = 1, .weight = 2 };

static char g_text[4] = "abc";


/* Rule 9.3 Exception 3 — an array initialised using a string literal needs no
   initializer for every element, and the braced form is the same initialisation
   written differently. Unbraced there is no initializer list to look at; braced
   there is one, with a single element supplied against sixteen declared, and it
   was reported. */
static char first_digit(void);
static char first_digit(void)
{
    static const char digits[16] = { "0123456789ABCDEF" };

    return digits[0];
}

static char first_letter(void);
static char first_letter(void)
{
    static const char letters[8] = { "abc" };

    return letters[0];
}

static int corner_x(void);                  //@ R207
static int corner_x(void)                   //@ R207
{
    (void)first_digit();
    (void)first_letter();

    return g_outer.corner.x + g_grid[0][0] + g_full[0] + g_sparse[2];
}
