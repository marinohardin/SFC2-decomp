#include "unsorted/tSFCTexMgr.h"
#include "Tiger/tvectormath.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040edae
void fn_0040edae()
{
    atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix (identity, 3x4) that no other function is known to use.
// FUNCTION: STARFLEETOP 0x0040edbf
tMatrix g_008e0630;

// FUNCTION: STARFLEETOP 0x0040edf1
// FUNCTION: STARFLEETOP 0x0040ede5
// FUNCTION: STARFLEETOP 0x0040eddb
tSFCTexMgrEx g_tSFCTexMgrEx;

// FUNCTION: STARFLEETOP 0x0040edfb
tSFCTexMgrEx::tSFCTexMgrEx()
{
}
