#include "shared.h"

int alpha_area(void)   //@ R207
{
    Frame frame;
    Width area;

    frame.columns = 4U;
    frame.rows    = 2U;
    area          = frame.columns * frame.rows;

    return (int)area;
}
