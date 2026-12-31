// HYPOTHESIS: the global's type is unknown
extern char g_008e0f38;

// FUNCTION: STARFLEETOP 0x004234cf
void* fn_004234cf()
{
    return &g_008e0f38;
}

#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004234ea
void fn_004234ea()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global matrix of unknown name; its initializer is tMatrix's default constructor.
// FUNCTION: STARFLEETOP 0x004234fb
tMatrix g_008f50d0;

#include "unsorted/tEntityMgr.h"

// FUNCTION: STARFLEETOP 0x0042352d
// FUNCTION: STARFLEETOP 0x00423521
// FUNCTION: STARFLEETOP 0x00423517
tEntityMgr g_tEntityMgr;
