#include "unsorted/nAsyncShipProcedures__tUpdateStores.h"
// The class is in nAsyncShipProcedures__tUpdateStores.h; empty lines keep the line numbers.



















using namespace nAsyncShipProcedures;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: shared shutdown callback registered at startup; its original name is unknown.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005898f3
void fn_005898f3()
{
	atexit(fn_004bd431);
}

// MATCH-ONLY: the body is empty on purpose. The destructor's 81 bytes are the compiler's own
// member and base destruction (the request at +0x4c, the smart pointer at +0x48, then the base),
// and both addresses build exact from it.
// FUNCTION: STARFLEETOP 0x00589a27
// FUNCTION: STARFLEETOP 0x00589a43
tUpdateStores::~tUpdateStores()
{
	// MATCH-ONLY: nothing to write; the compiler's member and base destruction is the whole body.
}
