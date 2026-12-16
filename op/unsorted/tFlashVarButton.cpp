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

// FUNCTION: STARFLEETOP 0x004ca0f1
void tFlashVarButton::vfunction30()
{
	int image = 0;
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	if ( fn_004ca1e5( &field_144, &image, field_70, true ) )
		fn_006849d0( image );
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
