//	tFlashVarButton.cpp: tFlashVarButton.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tFlashVarButton.h"

// FUNCTION: STARFLEETOP 0x004ca073
tFlashVarButton::tFlashVarButton()
{
	field_40 |= 8;
}

// The implicit destructor is compiled here, with the vftable the constructor refers to.
// FUNCTION: STARFLEETOP 0x004ca0bc ??_GtFlashVarButton@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004ca0d8 ??1tFlashVarButton@@UAE@XZ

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

// The adjustor thunks of the deleting destructor, in the other bases' vftables.
// FUNCTION: STARFLEETOP 0x004cad07 ??_EtFlashVarButton@@WBBA@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x004cad12 ??_EtFlashVarButton@@WBKA@AEPAXI@Z
