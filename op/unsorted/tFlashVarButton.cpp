//	tFlashVarButton.cpp: tFlashVarButton.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFlashVarButton.h"

// FUNCTION: STARFLEETOP 0x004ca073
tFlashVarButton::tFlashVarButton()
{
	field_40 |= 8;
}

// MATCH-ONLY: see the header. This declared destructor also stores tFlashVarButton's own vftables,
// which the original's implicit one (0x004ca0d8) does not, so that address is not claimed here.
// FUNCTION: STARFLEETOP 0x004ca0bc
tFlashVarButton::~tFlashVarButton()
{
}

// FUNCTION: STARFLEETOP 0x004ca138
void tFlashVarButton::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the original calls through the tFlasher part at +0x1a0 without the base
	// conversion's null check; vfunction2 by name is ambiguous here, so the part is reached
	// from its first member.
	tFlasher *flasher = (tFlasher *)((char *)&this->tFlasher::field_8 - 8);
	flasher->vfunction2( false );
	tVariableBtn::vfunction43( pt );
}
