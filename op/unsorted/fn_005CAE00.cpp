// Unit:      unsorted/fn_005CAE00.cpp
// Functions: 0x005cae00 to 0x005cae00, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"
#include "unsorted/fn_005cf073_owner.h"

#include "unsorted/fn_005cae00_owner.h"
#include "unsorted/tChatCtlrS.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cadf4
void fn_005cadf4()
{
	atexit( fn_004bd431 );
}
















// FUNCTION: STARFLEETOP 0x005cae00
fn_005cae00_owner::fn_005cae00_owner() : m_d0( new tChatCtlrS )
{
}
