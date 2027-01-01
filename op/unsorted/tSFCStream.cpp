#include "Tiger/tstring.h"
#include "Tiger/tvectormath.h"
#include "unsorted/sfcstreams.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040d5ea
void fn_0040d5ea()
{
    atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix (identity, 3x4) that no other function is known to use.
// FUNCTION: STARFLEETOP 0x0040d5fb
tMatrix g_008cc5d8;

// FUNCTION: STARFLEETOP 0x0040d60d
tSFCStream::tSFCStream(unsigned char* buffer, long size)
{
    fBuffer = buffer;
    fOwned = 0;
    fMaxPtr = fBuffer + size;
    fGetPtr = fBuffer;
    fPutPtr = fBuffer;
    fReadLock = 0;
    fWriteLock = 0;
    if (fBuffer == 0)
        fMaxPtr = 0;
    fTabNumber = 0;


}
