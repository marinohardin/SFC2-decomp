#include "unsorted/tFlashPToggle.h"

// FUNCTION: STARFLEETOP 0x004c920e
tFlashPToggle::tFlashPToggle()
{
	field_40 |= 8;
}

// The implicit destructor is compiled here, with the vftable the constructor refers to.
// FUNCTION: STARFLEETOP 0x004c9257 ??_GtFlashPToggle@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004c9273 ??1tFlashPToggle@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004c928c
void tFlashPToggle::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the original reaches the tFlasher part at +0x188 without the base conversion's null check
	// HYPOTHESIS: the compiler places the tFlasher part at +0x190 here, so the offset is reached from field_8
	tFlasher *flasher =(tFlasher *)((char *)&this->tFlasher::field_8 - 8);
	flasher->vfunction2( false );
	tPushToggle::vfunction43( pt );
}

// FUNCTION: STARFLEETOP 0x004c92bf
void tFlashPToggle::vfunction30()
{
	// MATCH-ONLY: tControl::vfunction30's body written out; the original calls its two callees here.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	int image = 0;
	if ( fn_004ca1e5( &field_144, &image, field_70, true ) )
		fn_006849d0( image );
}

// The adjustor thunks of the deleting destructor, in the other bases' vftables.
// FUNCTION: STARFLEETOP 0x004cad6a ??_EtFlashPToggle@@WBBA@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x004cad75 ??_EtFlashPToggle@@WBII@AEPAXI@Z
