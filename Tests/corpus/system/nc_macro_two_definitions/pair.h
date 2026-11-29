/* A macro that defines two objects at the one place it is expanded. The phase kept one
   fact per place whatever its name, so the second object was never asked about at all. */
#ifndef PAIR_H
#define PAIR_H

#include <stdint.h>

#define DECLARE_PAIR( first, second ) extern int32_t first; extern int32_t second;
#define DEFINE_PAIR( first, second ) int32_t first = 0; int32_t second = 0;

#endif
