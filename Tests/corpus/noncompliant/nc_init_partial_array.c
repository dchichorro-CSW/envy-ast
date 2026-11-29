/* R091 non-compliant: arrays where some elements are given values and the rest are
   left to be zeroed by a language rule the source never states, which Rule 9.3
   forbids — a deliberate zero then cannot be told from an element overlooked. */
static int g_partial[4] = {1, 2};          //@ R091 R207

static int g_single[3] = {5};              //@ R091 R207

static int g_scores[8] = {1, 2, 3}; //@ R091 R207

static int first_score(void);               //@ R207
static int first_score(void)                //@ R207
{
    return g_scores[0] + g_partial[0] + g_single[0];
}
