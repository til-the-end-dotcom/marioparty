// C library of the compiler (KMC): matherr.

#include "common.h"

// Called when a mathematical function gets a wrong argument. Does nothing, so that the caller sets the error number.
s32 matherr(void *exception) {
    return 0;
}
