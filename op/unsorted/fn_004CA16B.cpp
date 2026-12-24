//	fn_004CA16B.cpp: free-standing page unit; its first function is a member of tFlashButton.
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tFlashButton.h"
#include "unsorted/tTallyButton.h"

// FUNCTION: STARFLEETOP 0x004ca16b
void tFlashButton::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the original calls through the tFlasher part at +0x180 without the base
	// conversion's null check; vfunction2 by name is ambiguous here, so the part is reached
	// from its first member.
	tFlasher *flasher = (tFlasher *)((char *)&this->tFlasher::field_8 - 8);
	flasher->vfunction2( false );
	tPushBtnBase::vfunction43( pt );
}

// FUNCTION: STARFLEETOP 0x004ca19e
void tFlashButton::vfunction30()
{
	int image = 0;
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	if ( fn_004ca1e5( &field_140, &image, field_70, true ) )
		fn_006849d0( image );
}

// HYPOTHESIS: a factory for tTallyButton; the symbol table gives it no name.
// FUNCTION: STARFLEETOP 0x004ca305
tTallyButton *fn_004ca305()
{
	return new tTallyButton;
}
