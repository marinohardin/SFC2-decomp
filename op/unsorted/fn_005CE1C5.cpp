// Unit:      unsorted/fn_005CE1C5.cpp
// Functions: 0x005ce1c5 to 0x005ce1c5, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tRelay.h"
#include "unsorted/tNotifyCtrlS.h"
#include "unsorted/fn_005cf073_owner.h"

#include "unsorted/fn_005ce1c5_owner.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005ce1b9
void fn_005ce1b9()
{
	atexit( fn_004bd431 );
}








// FUNCTION: STARFLEETOP 0x005ce1c5
fn_005ce1c5_owner::fn_005ce1c5_owner() : m_d0( new tNotifyCtrlS )
{
}
