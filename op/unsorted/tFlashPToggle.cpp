#include "unsorted/tFlashPToggle.h"

// FUNCTION: STARFLEETOP 0x004c920e
tFlashPToggle::tFlashPToggle()
{
	field_40 |= 8;
}

// MATCH-ONLY: the original ~tFlashPToggle at 0x004c9273 stores only the tFlasher vftable (through this+0x188, null-checked) and tail-jumps to ~tPushToggle; this empty body stores all three vftables, so only the deleting form matches
// FUNCTION: STARFLEETOP 0x004c9257
tFlashPToggle::~tFlashPToggle()
{
}

// FUNCTION: STARFLEETOP 0x004c928c
void tFlashPToggle::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the original reaches the tFlasher part at +0x188 without the base conversion's null check
	// HYPOTHESIS: the compiler places the tFlasher part at +0x190 here, so the offset is reached from field_8
	tFlasher *flasher =(tFlasher *)((char *)&this->tFlasher::field_8 - 8);
	flasher->vfunction2( false );
	tPushToggle::vfunction43( pt );
}
