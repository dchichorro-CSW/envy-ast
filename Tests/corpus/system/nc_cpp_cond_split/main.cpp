/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.cpp
* Description: Source file of the whole-program case nc_cpp_cond_split.
********************************************************************************
*/

/* The #endif belongs in opens.hpp, not here.
 *
 * R442 is expected at the include: a header cannot carry an include guard while
 * it also leaves a conditional open. R429 is main() without a catch-all, which
 * every minimal C++ fixture trips and which is not what this case is about. */
#include "opens.hpp"   //@ R442

int main()   //@ R429
{
    return 0;
}
#endif
