//	tFlashShuttle.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
#include "unsorted/tFlashShuttle.h"

// FUNCTION: STARFLEETOP 0x004d6b3d
void tFlashShuttle::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the original calls through the tFlasher part at +0x190 without the base
	// conversion's null check, so the offset is reached from field_8
	tFlasher *flasher = (tFlasher *)((char *)&this->tFlasher::field_8 - 8);
	flasher->vfunction2( false );
	tShuttleButton::vfunction43( pt );
}

// FUNCTION: STARFLEETOP 0x004d6bb7
tFlashShuttle *fn_004d6bb7()
{
	return new tFlashShuttle;
}
